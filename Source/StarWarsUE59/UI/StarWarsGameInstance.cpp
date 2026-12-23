#include "UI/StarWarsGameInstance.h"
#include "Kismet/GameplayStatics.h"
#include "Framework/Application/SlateApplication.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"
#include "Dom/JsonObject.h"
#include "Dom/JsonValue.h"

DEFINE_LOG_CATEGORY_STATIC(LogStarWarsUI, Log, All);

// ============================================================================
// FStarWarsInputDeviceDetector
// ============================================================================

FStarWarsInputDeviceDetector::FStarWarsInputDeviceDetector(UStarWarsGameInstance* InOwner)
	: OwnerGameInstance(InOwner)
{
}

bool FStarWarsInputDeviceDetector::HandleKeyDownEvent(FSlateApplication& SlateApp, const FKeyEvent& InKeyEvent)
{
	if (!OwnerGameInstance.IsValid())
	{
		return false;
	}

	const FKey Key = InKeyEvent.GetKey();
	if (Key.IsGamepadKey())
	{
		// Distinguish DualSense vs Xbox when platform reports controller naming; default to Xbox glyph layout on Windows
		OwnerGameInstance->SetInputDevice(EInputDeviceType::GamepadXbox);
	}
	else if (!Key.IsTouch())
	{
		OwnerGameInstance->SetInputDevice(EInputDeviceType::KeyboardMouse);
	}
	return false;
}

bool FStarWarsInputDeviceDetector::HandleAnalogInputEvent(FSlateApplication& SlateApp, const FAnalogInputEvent& InAnalogInputEvent)
{
	if (!OwnerGameInstance.IsValid())
	{
		return false;
	}

	if (InAnalogInputEvent.GetKey().IsGamepadKey() && FMath::Abs(InAnalogInputEvent.GetAnalogValue()) >= AnalogDeadzone)
	{
		OwnerGameInstance->SetInputDevice(EInputDeviceType::GamepadXbox);
	}
	return false;
}

bool FStarWarsInputDeviceDetector::HandleMouseMoveEvent(FSlateApplication& SlateApp, const FPointerEvent& MouseEvent)
{
	if (!OwnerGameInstance.IsValid())
	{
		return false;
	}

	if (MouseEvent.GetCursorDelta().SizeSquared() >= MouseMoveThresholdSq)
	{
		OwnerGameInstance->SetInputDevice(EInputDeviceType::KeyboardMouse);
	}
	return false;
}

bool FStarWarsInputDeviceDetector::HandleMouseButtonDownEvent(FSlateApplication& SlateApp, const FPointerEvent& MouseEvent)
{
	if (OwnerGameInstance.IsValid())
	{
		OwnerGameInstance->SetInputDevice(EInputDeviceType::KeyboardMouse);
	}
	return false;
}

// ============================================================================
// UStarWarsGameInstance
// ============================================================================

UStarWarsGameInstance::UStarWarsGameInstance()
{
	PopulateDefaultChapterCatalog();
}

void UStarWarsGameInstance::Init()
{
	Super::Init();

	// Ensure catalog is populated and optionally synchronized with Data/Levels_1_To_10.json
	if (ChapterCatalog.Num() == 0)
	{
		PopulateDefaultChapterCatalog();
	}
	TryLoadChapterCatalogFromJson();

	// Load existing save or initialize clean state
	LoadOrCreateSaveGame();

	// Register Slate input preprocessor for instant KBM <-> Gamepad icon switching
	if (FSlateApplication::IsInitialized())
	{
		InputDeviceDetector = MakeShared<FStarWarsInputDeviceDetector>(this);
		FSlateApplication::Get().RegisterInputPreProcessor(InputDeviceDetector);
	}

	UE_LOG(LogStarWarsUI, Log, TEXT("StarWarsGameInstance initialized with %d unlocked chapters (1..10)."), ChapterCatalog.Num());
}

void UStarWarsGameInstance::Shutdown()
{
	if (FSlateApplication::IsInitialized() && InputDeviceDetector.IsValid())
	{
		FSlateApplication::Get().UnregisterInputPreProcessor(InputDeviceDetector);
		InputDeviceDetector.Reset();
	}

	Super::Shutdown();
}

bool UStarWarsGameInstance::LoadChapterDirectly(int32 ChapterNumber)
{
	FChapterLevelData TargetChapter;
	if (!GetChapterData(ChapterNumber, TargetChapter))
	{
		UE_LOG(LogStarWarsUI, Error, TEXT("LoadChapterDirectly failed: invalid ChapterNumber %d (expected 1..10)."), ChapterNumber);
		return false;
	}

	// Enforce direct-access rule: every chapter 1..10 is unlocked from start
	CurrentChapterIndex = TargetChapter.ChapterIndex;
	ActiveSpawnTag = TargetChapter.SpawnTag;

	if (!ActiveSaveGame)
	{
		LoadOrCreateSaveGame();
	}
	if (ActiveSaveGame)
	{
		ActiveSaveGame->LastPlayedChapter = CurrentChapterIndex;
		SaveProgress();
	}

	OnChapterLoadStarted.Broadcast(CurrentChapterIndex, TargetChapter);

	const FString TravelOptions = FString::Printf(
		TEXT("?Chapter=%d?SpawnTag=%s"),
		TargetChapter.ChapterIndex,
		*TargetChapter.SpawnTag.ToString());

	UE_LOG(LogStarWarsUI, Log, TEXT("Loading Chapter %d (%s - %s) at MapPath=%s Options=%s"),
		TargetChapter.ChapterIndex,
		*TargetChapter.LevelName.ToString(),
		*TargetChapter.PlanetName.ToString(),
		*TargetChapter.MapPath.ToString(),
		*TravelOptions);

	UGameplayStatics::OpenLevel(this, TargetChapter.MapPath, true, TravelOptions);
	return true;
}

void UStarWarsGameInstance::StartNewGame()
{
	ActiveSaveGame = Cast<UStarWarsSaveGame>(UGameplayStatics::CreateSaveGameObject(UStarWarsSaveGame::StaticClass()));
	if (ActiveSaveGame)
	{
		ActiveSaveGame->SaveSlotName = DefaultSaveSlotName;
		ActiveSaveGame->UserIndex = 0;
		ActiveSaveGame->LastPlayedChapter = 1;
		ActiveSaveGame->CompletedChapters.Empty();
		ActiveSaveGame->AvailableSkillPoints = 0;
		ActiveSaveGame->UnlockedSkillIds.Empty();
		ActiveSaveGame->CompletedTutorialEvents.Empty();
		ActiveSaveGame->LastSavedTimestamp = FDateTime::UtcNow();
		SaveProgress();
	}

	LoadChapterDirectly(1);
}

bool UStarWarsGameInstance::ContinueGame()
{
	if (!HasSaveGame())
	{
		UE_LOG(LogStarWarsUI, Warning, TEXT("ContinueGame called with no existing save slot."));
		return false;
	}

	UStarWarsSaveGame* LoadedSave = LoadOrCreateSaveGame();
	const int32 ResumeChapter = LoadedSave ? FMath::Clamp(LoadedSave->LastPlayedChapter, 1, 10) : 1;
	return LoadChapterDirectly(ResumeChapter);
}

void UStarWarsGameInstance::ReturnToMainMenu()
{
	UGameplayStatics::SetGlobalTimeDilation(GetWorld(), 1.0f);
	UGameplayStatics::OpenLevel(this, MainMenuMapPath, true);
}

bool UStarWarsGameInstance::HasSaveGame() const
{
	return UGameplayStatics::DoesSaveGameExist(DefaultSaveSlotName, 0);
}

bool UStarWarsGameInstance::SaveProgress()
{
	if (!ActiveSaveGame)
	{
		ActiveSaveGame = Cast<UStarWarsSaveGame>(UGameplayStatics::CreateSaveGameObject(UStarWarsSaveGame::StaticClass()));
	}

	if (!ActiveSaveGame)
	{
		return false;
	}

	ActiveSaveGame->SaveSlotName = DefaultSaveSlotName;
	ActiveSaveGame->UserIndex = 0;
	ActiveSaveGame->LastSavedTimestamp = FDateTime::UtcNow();

	return UGameplayStatics::SaveGameToSlot(ActiveSaveGame, DefaultSaveSlotName, 0);
}

UStarWarsSaveGame* UStarWarsGameInstance::LoadOrCreateSaveGame()
{
	if (UGameplayStatics::DoesSaveGameExist(DefaultSaveSlotName, 0))
	{
		ActiveSaveGame = Cast<UStarWarsSaveGame>(UGameplayStatics::LoadGameFromSlot(DefaultSaveSlotName, 0));
	}

	if (!ActiveSaveGame)
	{
		ActiveSaveGame = Cast<UStarWarsSaveGame>(UGameplayStatics::CreateSaveGameObject(UStarWarsSaveGame::StaticClass()));
		if (ActiveSaveGame)
		{
			ActiveSaveGame->SaveSlotName = DefaultSaveSlotName;
			ActiveSaveGame->UserIndex = 0;
			ActiveSaveGame->LastPlayedChapter = 1;
		}
	}

	return ActiveSaveGame;
}

void UStarWarsGameInstance::MarkTutorialCompleted(FName TutorialId)
{
	if (TutorialId.IsNone())
	{
		return;
	}

	if (!ActiveSaveGame)
	{
		LoadOrCreateSaveGame();
	}

	if (ActiveSaveGame && !ActiveSaveGame->CompletedTutorialEvents.Contains(TutorialId))
	{
		ActiveSaveGame->CompletedTutorialEvents.Add(TutorialId);
		SaveProgress();
	}
}

bool UStarWarsGameInstance::IsTutorialCompleted(FName TutorialId) const
{
	return ActiveSaveGame && ActiveSaveGame->CompletedTutorialEvents.Contains(TutorialId);
}

bool UStarWarsGameInstance::GetChapterData(int32 ChapterNumber, FChapterLevelData& OutData) const
{
	for (const FChapterLevelData& Entry : ChapterCatalog)
	{
		if (Entry.ChapterIndex == ChapterNumber)
		{
			OutData = Entry;
			return true;
		}
	}
	return false;
}

void UStarWarsGameInstance::SetInputDevice(EInputDeviceType NewDevice)
{
	if (CurrentInputDevice != NewDevice)
	{
		CurrentInputDevice = NewDevice;
		OnInputDeviceChanged.Broadcast(CurrentInputDevice);
	}
}

void UStarWarsGameInstance::ApplyAndSaveUserSettings(const FStarWarsUserSettings& NewSettings)
{
	if (!ActiveSaveGame)
	{
		LoadOrCreateSaveGame();
	}

	if (ActiveSaveGame)
	{
		ActiveSaveGame->UserSettings = NewSettings;
		SaveProgress();
	}
}

void UStarWarsGameInstance::PopulateDefaultChapterCatalog()
{
	ChapterCatalog.Empty(10);

	auto AddChapter = [this](
		int32 Index,
		const TCHAR* Name,
		const TCHAR* Planet,
		const TCHAR* Biome,
		const TCHAR* MapPath,
		EChapterMountType Mount,
		const TCHAR* SpawnTag,
		const TCHAR* Synopsis,
		std::initializer_list<const TCHAR*> Abilities)
	{
		FChapterLevelData Data;
		Data.ChapterIndex = Index;
		Data.LevelName = FText::FromString(Name);
		Data.PlanetName = FText::FromString(Planet);
		Data.BiomeDescription = FText::FromString(Biome);
		Data.MapPath = FName(MapPath);
		Data.DefaultMountType = Mount;
		Data.SpawnTag = FName(SpawnTag);
		Data.BriefingSynopsis = FText::FromString(Synopsis);
		for (const TCHAR* Ability : Abilities)
		{
			Data.UnlockedAbilities.Add(FName(Ability));
		}
		Data.bAlwaysUnlocked = true;
		ChapterCatalog.Add(Data);
	};

	AddChapter(1,
		TEXT("Cenizas del Desguace"), TEXT("Bracca"), TEXT("Industrial Shipbreaking Yard / Acid Rain Night"),
		TEXT("/Game/Maps/L01_Bracca_Scrapyard"), EChapterMountType::None, TEXT("Spawn_L01_ScrapyardIntro"),
		TEXT("Tras cinco años oculto como desguazador en Bracca, la Inquisición detecta la Llave-Holocrón de Kaelen Varr. Enciende tu sable de luz, escapa del cementerio de naves bajo la lluvia ácida y aborda la Aegis-9."),
		{ TEXT("SaberAttackCombo"), TEXT("BlockAndPerfectParry"), TEXT("StepDodgeAndRoll"), TEXT("WallRun"), TEXT("ForcePush") });

	AddChapter(2,
		TEXT("La Aguja Sumergida"), TEXT("Bogano"), TEXT("Wind-Swept Limestone Mesas / Sunken Jedi Ruins"),
		TEXT("/Game/Maps/L02_Bogano_SunkenSpire"), EChapterMountType::BiologicalCreature, TEXT("Spawn_L02_AegisLandingPad"),
		TEXT("Aterriza en las mesetas de Bogano, domestica a una montura biológica Korrak para cruzar los cañones y recupera el primer nodo del Archivo Kyber oculto en la Aguja Sumergida."),
		{ TEXT("SaberAttackCombo"), TEXT("BlockAndPerfectParry"), TEXT("ForcePush"), TEXT("ForcePull"), TEXT("BioMountRiding") });

	AddChapter(3,
		TEXT("Dosel Bioluminiscente"), TEXT("Felucia"), TEXT("Bioluminescent Fungal Jungle / Canopy Swamps"),
		TEXT("/Game/Maps/L03_Felucia_BiolumeCanopy"), EChapterMountType::BiologicalCreature, TEXT("Spawn_L03_CanopyOutpost"),
		TEXT("Infíltrate en las selvas verticales de Felucia a lomos del Vexar, repara el emisor secundario para dominar la postura Double-Bladed y rescata el segundo nodo antes de que el Imperio arrase el dosel."),
		{ TEXT("SaberAttackCombo"), TEXT("ForcePush"), TEXT("ForcePull"), TEXT("BioMountRiding"), TEXT("DoubleBladedDeflect") });

	AddChapter(4,
		TEXT("La Fundición Imperial"), TEXT("Lothal"), TEXT("Industrial Steppe / Plasma Foundry Complex"),
		TEXT("/Game/Maps/L04_Lothal_ImperialFoundry"), EChapterMountType::RepulsorSpeeder, TEXT("Spawn_L04_SteppeOverlook"),
		TEXT("Roba un Speeder Repulsor Valkyrie-7 en las llanuras de Lothal, burla los convoyes imperiales a máxima velocidad, despierta el poder Force Slow y recupera el tercer nodo dentro de la Fundición 7."),
		{ TEXT("SaberAttackCombo"), TEXT("ForcePush"), TEXT("ForcePull"), TEXT("ForceSlow"), TEXT("SpeederPiloting") });

	AddChapter(5,
		TEXT("Persecución en el Mar de Dunas"), TEXT("Tatooine"), TEXT("Twin-Sun Dune Sea / Red Sandstone Canyons"),
		TEXT("/Game/Maps/L05_Tatooine_DuneSeaChase"), EChapterMountType::RepulsorSpeeder, TEXT("Spawn_L05_BeggarsCanyonRidge"),
		TEXT("La Décima Hermana ha tendido una emboscada en el Cañón del Mendigo. Pilota el Valkyrie-7 bajo el fuego de cazas TIE, domina la postura Dual-Wield y enfréntate a tu perseguidora en un duelo decisivo."),
		{ TEXT("SaberAttackCombo"), TEXT("ForcePush"), TEXT("ForcePull"), TEXT("ForceSlow"), TEXT("SpeederPiloting"), TEXT("DualWieldAutoParry") });

	AddChapter(6,
		TEXT("El Glaciar Fracturado"), TEXT("Ilum"), TEXT("Shattered Sapphire Glacier / Kyber Crystal Caverns"),
		TEXT("/Game/Maps/L06_Ilum_ShatteredGlacier"), EChapterMountType::BiologicalCreature, TEXT("Spawn_L06_GlacierCamp"),
		TEXT("Con tu cristal Kyber agrietado, cabalga el Boreal a través de las ventiscas de Ilum, desbloquea Force Slam y forja un nuevo cristal antes de que las excavadoras de Lord Malakor colapsen las cavernas."),
		{ TEXT("SaberAttackCombo"), TEXT("ForcePush"), TEXT("ForcePull"), TEXT("ForceSlow"), TEXT("ForceSlam"), TEXT("BioMountRiding") });

	AddChapter(7,
		TEXT("El Cañón de Sangre"), TEXT("Dathomir"), TEXT("Crimson Basalt Canyons / Emerald Mist Swamps"),
		TEXT("/Game/Maps/L07_Dathomir_BloodCanyon"), EChapterMountType::BiologicalCreature, TEXT("Spawn_L07_MistMarshLanding"),
		TEXT("Cruza los pantanos venenosos de Dathomir sobre el anfibio Siltback, desbloquea la devastadora postura Crossguard y purifica el sexto nodo antes de que los Acólitos Oscuros corrompan la red Kyber."),
		{ TEXT("SaberAttackCombo"), TEXT("ForcePush"), TEXT("ForcePull"), TEXT("ForceSlow"), TEXT("ForceSlam"), TEXT("CrossguardGuardBreak") });

	AddChapter(8,
		TEXT("Dique Seco Orbital"), TEXT("Corellia"), TEXT("Upper-Atmosphere Orbital Shipyard / Partial Gravity"),
		TEXT("/Game/Maps/L08_Corellia_OrbitalDrydock"), EChapterMountType::RepulsorSpeeder, TEXT("Spawn_L08_DrydockAirlock12"),
		TEXT("Acopla en secreto en los astilleros orbitales de Corellia, pilota el Valkyrie-7 sobre el casco de un Destructor en construcción, domina el Force Dash aéreo y derrota al sindicato de Krall-09."),
		{ TEXT("SaberAttackCombo"), TEXT("ForceSlow"), TEXT("ForceSlam"), TEXT("ForceDashAir"), TEXT("SpeederPiloting") });

	AddChapter(9,
		TEXT("Catacumbas de Obsidiana"), TEXT("Moraband"), TEXT("Volcanic Black-Sand Valley / Ancient Sith Catacombs"),
		TEXT("/Game/Maps/L09_Moraband_SithCatacombs"), EChapterMountType::None, TEXT("Spawn_L09_ValleyThreshold"),
		TEXT("Desciende en solitario a las catacumbas de Moraband guiado únicamente por el brillo de tu sable, resiste la tentación del Lado Oscuro y recupera los nodos 8 y 9 enfrentando al Espectro de Darth Velor."),
		{ TEXT("SaberAttackCombo"), TEXT("ForcePush"), TEXT("ForcePull"), TEXT("ForceSlow"), TEXT("ForceSlam"), TEXT("ForceDashAir"), TEXT("MidComboStanceSwitch") });

	AddChapter(10,
		TEXT("La Ciudadela Kyber"), TEXT("Tython"), TEXT("Mystic Storm Mountains / Floating Kyber Citadel"),
		TEXT("/Game/Maps/L10_Tython_KyberCitadel"), EChapterMountType::Both, TEXT("Spawn_L10_StormRidgeAssault"),
		TEXT("El asalto final en el mundo natal de los Jedi. Combina montura biológica, Speeder bajo bombardeo orbital, parkour maestro y las cuatro posturas de sable para derrotar a Lord Malakor y restaurar el Archivo Kyber."),
		{ TEXT("SaberAttackCombo"), TEXT("ForcePush"), TEXT("ForcePull"), TEXT("ForceSlow"), TEXT("ForceSlam"), TEXT("ForceDashAir"), TEXT("MidComboStanceSwitch"), TEXT("BioMountRiding"), TEXT("SpeederPiloting") });
}

void UStarWarsGameInstance::TryLoadChapterCatalogFromJson()
{
	const FString JsonPath = FPaths::Combine(FPaths::ProjectDir(), TEXT("Data/Levels_1_To_10.json"));
	FString JsonContent;
	if (!FFileHelper::LoadFileToString(JsonContent, *JsonPath))
	{
		return;
	}

	TSharedPtr<FJsonValue> RootValue;
	const TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(JsonContent);
	if (!FJsonSerializer::Deserialize(Reader, RootValue) || !RootValue.IsValid())
	{
		UE_LOG(LogStarWarsUI, Warning, TEXT("Could not parse %s; keeping built-in 10-chapter catalog."), *JsonPath);
		return;
	}

	const TArray<TSharedPtr<FJsonValue>>* LevelsArray = nullptr;
	if (RootValue->Type == EJson::Array)
	{
		LevelsArray = &RootValue->AsArray();
	}
	else if (RootValue->Type == EJson::Object)
	{
		const TSharedPtr<FJsonObject> RootObj = RootValue->AsObject();
		if (RootObj.IsValid())
		{
			if (!RootObj->TryGetArrayField(TEXT("levels"), LevelsArray))
			{
				RootObj->TryGetArrayField(TEXT("Levels"), LevelsArray);
			}
		}
	}

	if (!LevelsArray || LevelsArray->Num() == 0)
	{
		return;
	}

	TArray<FChapterLevelData> ParsedChapters;
	for (const TSharedPtr<FJsonValue>& ItemVal : *LevelsArray)
	{
		const TSharedPtr<FJsonObject> Obj = ItemVal.IsValid() ? ItemVal->AsObject() : nullptr;
		if (!Obj.IsValid())
		{
			continue;
		}

		FChapterLevelData Data;
		int32 ChapterNum = ParsedChapters.Num() + 1;
		Obj->TryGetNumberField(TEXT("ChapterNumber"), ChapterNum);
		Data.ChapterIndex = ChapterNum;

		FString TempStr;
		if (Obj->TryGetStringField(TEXT("LevelName"), TempStr) || Obj->TryGetStringField(TEXT("Title"), TempStr))
		{
			Data.LevelName = FText::FromString(TempStr);
		}
		if (Obj->TryGetStringField(TEXT("PlanetName"), TempStr))
		{
			Data.PlanetName = FText::FromString(TempStr);
		}
		if (Obj->TryGetStringField(TEXT("Biome"), TempStr))
		{
			Data.BiomeDescription = FText::FromString(TempStr);
		}
		if (Obj->TryGetStringField(TEXT("MapPath"), TempStr))
		{
			Data.MapPath = FName(*TempStr);
		}
		if (Obj->TryGetStringField(TEXT("MountType"), TempStr))
		{
			Data.DefaultMountType = ParseMountTypeFromString(TempStr);
		}
		if (Obj->TryGetStringField(TEXT("SpawnTag"), TempStr))
		{
			Data.SpawnTag = FName(*TempStr);
		}
		if (Obj->TryGetStringField(TEXT("BriefingText"), TempStr))
		{
			Data.BriefingSynopsis = FText::FromString(TempStr);
		}

		const TArray<TSharedPtr<FJsonValue>>* AbilitiesArr = nullptr;
		if (Obj->TryGetArrayField(TEXT("UnlockedAbilities"), AbilitiesArr) && AbilitiesArr)
		{
			for (const TSharedPtr<FJsonValue>& AbVal : *AbilitiesArr)
			{
				FString AbStr;
				if (AbVal.IsValid() && AbVal->TryGetString(AbStr))
				{
					Data.UnlockedAbilities.Add(FName(*AbStr));
				}
			}
		}

		// Always unlocked by design specification
		Data.bAlwaysUnlocked = true;
		ParsedChapters.Add(Data);
	}

	if (ParsedChapters.Num() == 10)
	{
		ParsedChapters.Sort([](const FChapterLevelData& A, const FChapterLevelData& B)
		{
			return A.ChapterIndex < B.ChapterIndex;
		});
		ChapterCatalog = MoveTemp(ParsedChapters);
		UE_LOG(LogStarWarsUI, Log, TEXT("Synchronized 10-chapter catalog from %s."), *JsonPath);
	}
}

EChapterMountType UStarWarsGameInstance::ParseMountTypeFromString(const FString& MountString)
{
	const FString Lower = MountString.ToLower();
	if (Lower.Contains(TEXT("both")) || (Lower.Contains(TEXT("bio")) && Lower.Contains(TEXT("speeder"))))
	{
		return EChapterMountType::Both;
	}
	if (Lower.Contains(TEXT("speeder")) || Lower.Contains(TEXT("repulsor")))
	{
		return EChapterMountType::RepulsorSpeeder;
	}
	if (Lower.Contains(TEXT("bio")) || Lower.Contains(TEXT("creature")) || Lower.Contains(TEXT("criatura")))
	{
		return EChapterMountType::BiologicalCreature;
	}
	return EChapterMountType::None;
}
