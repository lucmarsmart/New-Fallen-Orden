#include "UI/DiegeticTutorialWidget.h"
#include "Components/TextBlock.h"
#include "Components/Border.h"
#include "Components/ProgressBar.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/App.h"

UDiegeticTutorialWidget::UDiegeticTutorialWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	PopulateDefaultTutorialCatalog();
}

void UDiegeticTutorialWidget::NativeConstruct()
{
	Super::NativeConstruct();

	CachedGameInstance = Cast<UStarWarsGameInstance>(GetGameInstance());
	if (CachedGameInstance.IsValid())
	{
		CachedGameInstance->OnInputDeviceChanged.AddDynamic(this, &UDiegeticTutorialWidget::HandleInputDeviceChanged);
	}

	CurrentOpacity = 0.0f;
	TargetOpacity = 0.0f;
	SetRenderOpacity(0.0f);
	SetVisibility(ESlateVisibility::Collapsed);
}

void UDiegeticTutorialWidget::NativeDestruct()
{
	// Always guarantee unpausing and restoring normal time dilation so the game can never get stuck frozen
	if (UWorld* World = GetWorld())
	{
		UGameplayStatics::SetGamePaused(World, false);
		UGameplayStatics::SetGlobalTimeDilation(World, 1.0f);
	}
	bHardPauseActive = false;
	bTacticalSlowMoActive = false;

	if (CachedGameInstance.IsValid())
	{
		CachedGameInstance->OnInputDeviceChanged.RemoveDynamic(this, &UDiegeticTutorialWidget::HandleInputDeviceChanged);
	}

	Super::NativeDestruct();
}

void UDiegeticTutorialWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	if (!bIsPromptActive && CurrentOpacity <= KINDA_SMALL_NUMBER)
	{
		return;
	}

	// Recover real-world delta time so fades and timers stay responsive even during hard pause or tactical slow-motion
	float RealDeltaTime = InDeltaTime;
	if (bHardPauseActive)
	{
		RealDeltaTime = FMath::Clamp(static_cast<float>(FApp::GetDeltaTime()), 0.0f, 0.1f);
	}
	else
	{
		float TimeDilation = 1.0f;
		if (const UWorld* World = GetWorld())
		{
			TimeDilation = FMath::Max(UGameplayStatics::GetGlobalTimeDilation(World), 0.0001f);
		}
		RealDeltaTime = FMath::Clamp(InDeltaTime / TimeDilation, 0.0f, 0.1f);
	}

	// Smooth fade in / fade out
	const float InterpSpeed = bIsFadingOut ? FadeOutSpeed : FadeInSpeed;
	CurrentOpacity = FMath::FInterpTo(CurrentOpacity, TargetOpacity, RealDeltaTime, InterpSpeed);
	SetRenderOpacity(CurrentOpacity);

	if (bIsPromptActive && !bIsFadingOut)
	{
		// During a hard attack pause, stay frozen until the player presses the required button / completes the action
		if (!bHardPauseActive)
		{
			ElapsedRealTime += RealDeltaTime;

			if (Bar_DurationTimer && ActivePromptData.DisplayDuration > 0.0f)
			{
				const float RemainingRatio = FMath::Clamp(1.0f - (ElapsedRealTime / ActivePromptData.DisplayDuration), 0.0f, 1.0f);
				Bar_DurationTimer->SetPercent(RemainingRatio);
			}

			// Auto-dismiss if action completion is not required OR fallback timeout expires (2.0x duration when slow-mo is off)
			const float EffectiveTimeout = ActivePromptData.bRequireActionCompletion
				? (bTacticalSlowMoActive ? 12.0f : ActivePromptData.DisplayDuration * 2.0f)
				: ActivePromptData.DisplayDuration;

			if (ElapsedRealTime >= EffectiveTimeout)
			{
				DismissCurrentPrompt();
			}
		}
		else if (Bar_DurationTimer)
		{
			Bar_DurationTimer->SetPercent(1.0f);
		}
	}
	else if (bIsFadingOut && CurrentOpacity <= 0.02f)
	{
		CurrentOpacity = 0.0f;
		SetRenderOpacity(0.0f);
		SetVisibility(ESlateVisibility::Collapsed);
		bIsPromptActive = false;
		bIsFadingOut = false;
		ActivePromptData = FTutorialPromptData();

		AdvanceQueue();
	}
}

void UDiegeticTutorialWidget::ShowTutorialPrompt(ETutorialEvent EventType, bool bForceRepeat)
{
	if (EventType == ETutorialEvent::None)
	{
		return;
	}

	const FTutorialPromptData* FoundData = TutorialCatalog.Find(EventType);
	if (!FoundData)
	{
		return;
	}

	// Skip if already completed in SaveGame unless explicitly forced
	if (!bForceRepeat && FoundData->bShowOncePerSave && CachedGameInstance.IsValid())
	{
		if (CachedGameInstance->IsTutorialCompleted(GetTutorialSaveId(EventType)))
		{
			return;
		}
	}

	// Avoid duplicate entries in queue or currently active prompt
	if ((bIsPromptActive && ActivePromptData.EventType == EventType) || PromptQueue.Contains(EventType))
	{
		return;
	}

	PromptQueue.Add(EventType);

	if (!bIsPromptActive)
	{
		AdvanceQueue();
	}
}

void UDiegeticTutorialWidget::TriggerAttackPauseTutorial(ETutorialEvent AttackCounterEvent, bool bForceRepeat)
{
	if (AttackCounterEvent == ETutorialEvent::None)
	{
		return;
	}

	const FTutorialPromptData* FoundData = TutorialCatalog.Find(AttackCounterEvent);
	if (!FoundData)
	{
		return;
	}

	// Skip if already completed in SaveGame unless explicitly forced
	if (!bForceRepeat && FoundData->bShowOncePerSave && CachedGameInstance.IsValid())
	{
		if (CachedGameInstance->IsTutorialCompleted(GetTutorialSaveId(AttackCounterEvent)))
		{
			return;
		}
	}

	// Remove from pending queue if it was waiting behind another prompt
	PromptQueue.Remove(AttackCounterEvent);

	// If another prompt is currently active (and not the same event), preserve it at the front of the queue
	if (bIsPromptActive && ActivePromptData.EventType != AttackCounterEvent)
	{
		if (!bIsFadingOut && ActivePromptData.EventType != ETutorialEvent::None && !PromptQueue.Contains(ActivePromptData.EventType))
		{
			PromptQueue.Insert(ActivePromptData.EventType, 0);
		}
		RestoreNormalGameSpeed();
	}

	// Immediately prioritize and display with a true hard tactical freeze
	DisplayPromptInternal(*FoundData, true);
}

void UDiegeticTutorialWidget::NotifyActionCompleted(ETutorialEvent CompletedEvent)
{
	if (CompletedEvent == ETutorialEvent::None)
	{
		return;
	}

	if (CachedGameInstance.IsValid())
	{
		CachedGameInstance->MarkTutorialCompleted(GetTutorialSaveId(CompletedEvent));
	}

	// Remove from pending queue if it was waiting
	PromptQueue.Remove(CompletedEvent);

	if (bIsPromptActive && ActivePromptData.EventType == CompletedEvent)
	{
		RestoreNormalGameSpeed();

		if (Txt_CompletionFeedback)
		{
			Txt_CompletionFeedback->SetText(NSLOCTEXT("StarWarsUI", "TutorialCompleted", "DOMINADO"));
			Txt_CompletionFeedback->SetVisibility(ESlateVisibility::HitTestInvisible);
		}

		OnTutorialCompleted.Broadcast(CompletedEvent);
		DismissCurrentPrompt();
	}
}

void UDiegeticTutorialWidget::DismissCurrentPrompt()
{
	if (!bIsPromptActive)
	{
		return;
	}

	RestoreNormalGameSpeed();
	bIsFadingOut = true;
	TargetOpacity = 0.0f;
}

void UDiegeticTutorialWidget::GetRequiredKeys(FKey& OutKBMKey, FKey& OutGamepadKey) const
{
	OutKBMKey = ActivePromptData.RequiredKBMKey;
	OutGamepadKey = ActivePromptData.RequiredGamepadKey;
}

void UDiegeticTutorialWidget::AdvanceQueue()
{
	while (PromptQueue.Num() > 0)
	{
		const ETutorialEvent NextEvent = PromptQueue[0];
		PromptQueue.RemoveAt(0);

		if (const FTutorialPromptData* Data = TutorialCatalog.Find(NextEvent))
		{
			DisplayPromptInternal(*Data);
			return;
		}
	}
}

void UDiegeticTutorialWidget::DisplayPromptInternal(const FTutorialPromptData& PromptData, bool bForceHardPause)
{
	ActivePromptData = PromptData;
	bIsPromptActive = true;
	bIsFadingOut = false;
	ElapsedRealTime = 0.0f;
	TargetOpacity = 1.0f;

	SetVisibility(ESlateVisibility::HitTestInvisible);

	if (Txt_TutorialHeader)
	{
		Txt_TutorialHeader->SetText(PromptData.HeaderTitle);
	}
	if (Txt_CompletionFeedback)
	{
		Txt_CompletionFeedback->SetVisibility(ESlateVisibility::Collapsed);
	}
	if (Bar_DurationTimer)
	{
		Bar_DurationTimer->SetPercent(1.0f);
	}

	const EInputDeviceType ActiveDevice = CachedGameInstance.IsValid()
		? CachedGameInstance->GetCurrentInputDevice()
		: EInputDeviceType::KeyboardMouse;
	ApplyInputDeviceVisuals(ActiveDevice);

	// Hard pause takes priority when triggered on an incoming enemy attack
	if (bForceHardPause || PromptData.bUseHardPauseOnAttack)
	{
		ApplyHardAttackPause(true);
	}
	else
	{
		// Respect user accessibility setting for tactical tutorial slow-motion
		bool bAllowSlowMo = PromptData.bUseTacticalSlowMo;
		if (bAllowSlowMo && CachedGameInstance.IsValid() && CachedGameInstance->GetActiveSaveGame())
		{
			bAllowSlowMo = CachedGameInstance->GetActiveSaveGame()->UserSettings.bEnableTacticalTutorialSlowMo;
		}

		if (bAllowSlowMo)
		{
			ApplyTacticalSlowMo(true, PromptData.TacticalTimeDilation);
		}
	}

	OnTutorialDisplayed.Broadcast(PromptData.EventType);
}

void UDiegeticTutorialWidget::ApplyInputDeviceVisuals(EInputDeviceType DeviceType)
{
	if (!bIsPromptActive)
	{
		return;
	}

	FText BodyText = ActivePromptData.KBMInstruction;
	FText BadgeText = ActivePromptData.KBMKeyBadge;

	if (DeviceType == EInputDeviceType::GamepadDualSense)
	{
		BodyText = ActivePromptData.GamepadDualSenseInstruction;
		BadgeText = ActivePromptData.GamepadDualSenseBadge;
	}
	else if (DeviceType != EInputDeviceType::KeyboardMouse)
	{
		BodyText = ActivePromptData.GamepadXboxInstruction;
		BadgeText = ActivePromptData.GamepadXboxBadge;
	}

	if (Txt_TutorialBody)
	{
		Txt_TutorialBody->SetText(BodyText);
	}
	if (Txt_InputKeyBadge)
	{
		Txt_InputKeyBadge->SetText(BadgeText);
	}
}

void UDiegeticTutorialWidget::ApplyTacticalSlowMo(bool bEnable, float DilationValue)
{
	if (bEnable == bTacticalSlowMoActive)
	{
		return;
	}

	if (UWorld* World = GetWorld())
	{
		UGameplayStatics::SetGlobalTimeDilation(World, bEnable ? FMath::Clamp(DilationValue, 0.0001f, 1.0f) : 1.0f);
		bTacticalSlowMoActive = bEnable;
	}
}

void UDiegeticTutorialWidget::ApplyHardAttackPause(bool bEnable)
{
	if (bEnable == bHardPauseActive)
	{
		return;
	}

	if (UWorld* World = GetWorld())
	{
		if (bEnable)
		{
			UGameplayStatics::SetGlobalTimeDilation(World, 0.0001f);
			UGameplayStatics::SetGamePaused(World, true);
			bHardPauseActive = true;
			bTacticalSlowMoActive = false;
		}
		else
		{
			UGameplayStatics::SetGamePaused(World, false);
			UGameplayStatics::SetGlobalTimeDilation(World, 1.0f);
			bHardPauseActive = false;
			bTacticalSlowMoActive = false;
		}
	}
}

void UDiegeticTutorialWidget::RestoreNormalGameSpeed()
{
	if (bHardPauseActive)
	{
		ApplyHardAttackPause(false);
	}
	if (bTacticalSlowMoActive)
	{
		ApplyTacticalSlowMo(false);
	}
}

void UDiegeticTutorialWidget::HandleInputDeviceChanged(EInputDeviceType NewDevice)
{
	ApplyInputDeviceVisuals(NewDevice);
}

FName UDiegeticTutorialWidget::GetTutorialSaveId(ETutorialEvent EventType)
{
	const UEnum* EnumPtr = StaticEnum<ETutorialEvent>();
	if (EnumPtr)
	{
		return FName(*EnumPtr->GetNameStringByValue(static_cast<int64>(EventType)));
	}
	return NAME_None;
}

void UDiegeticTutorialWidget::PopulateDefaultTutorialCatalog()
{
	TutorialCatalog.Empty();

	auto RegisterPrompt = [this](
		ETutorialEvent Event,
		const TCHAR* Title,
		const TCHAR* KBMText, const TCHAR* KBMBadge,
		const TCHAR* XboxText, const TCHAR* XboxBadge,
		const TCHAR* PSText, const TCHAR* PSBadge,
		bool bTacticalSlowMo,
		bool bHardPauseOnAttack,
		bool bRequireCompletion,
		float Duration,
		const FKey& KBMKey = FKey(),
		const FKey& GamepadKey = FKey())
	{
		FTutorialPromptData Data;
		Data.EventType = Event;
		Data.HeaderTitle = FText::FromString(Title);
		Data.KBMInstruction = FText::FromString(KBMText);
		Data.KBMKeyBadge = FText::FromString(KBMBadge);
		Data.GamepadXboxInstruction = FText::FromString(XboxText);
		Data.GamepadXboxBadge = FText::FromString(XboxBadge);
		Data.GamepadDualSenseInstruction = FText::FromString(PSText);
		Data.GamepadDualSenseBadge = FText::FromString(PSBadge);
		Data.bUseTacticalSlowMo = bTacticalSlowMo;
		Data.TacticalTimeDilation = 0.12f;
		Data.bUseHardPauseOnAttack = bHardPauseOnAttack;
		Data.bRequireActionCompletion = bRequireCompletion;
		Data.DisplayDuration = Duration;
		Data.bShowOncePerSave = true;
		Data.RequiredKBMKey = KBMKey;
		Data.RequiredGamepadKey = GamepadKey;
		TutorialCatalog.Add(Event, Data);
	};

	RegisterPrompt(ETutorialEvent::LightAttack,
		TEXT("COMBATE CON SABLE"),
		TEXT("Haz clic izquierdo [LMB] para atacar con el sable de luz"), TEXT("LMB"),
		TEXT("Presiona [X] para atacar con el sable de luz"), TEXT("X"),
		TEXT("Presiona [□] para atacar con el sable de luz"), TEXT("□"),
		false, true, true, 6.0f, EKeys::LeftMouseButton, EKeys::Gamepad_FaceButton_Left);

	RegisterPrompt(ETutorialEvent::HeavyAttack,
		TEXT("ATAQUE PESADO"),
		TEXT("Presiona [F] para ejecutar un ataque pesado rompedor de guardia"), TEXT("F"),
		TEXT("Presiona [Y] para ejecutar un ataque pesado rompedor de guardia"), TEXT("Y"),
		TEXT("Presiona [△] para ejecutar un ataque pesado rompedor de guardia"), TEXT("△"),
		false, false, true, 6.5f, EKeys::F, EKeys::Gamepad_FaceButton_Top);

	RegisterPrompt(ETutorialEvent::BlockAndParry,
		TEXT("PARRY PERFECTO"),
		TEXT("Presiona [Clic derecho] justo antes del impacto para hacer Parry y romper la postura"), TEXT("RMB"),
		TEXT("Presiona [LB] justo antes del impacto para hacer Parry y romper la postura"), TEXT("LB"),
		TEXT("Presiona [L1] justo antes del impacto para hacer Parry y romper la postura"), TEXT("L1"),
		true, true, true, 7.5f, EKeys::RightMouseButton, EKeys::Gamepad_LeftShoulder);

	RegisterPrompt(ETutorialEvent::StepDodgeAndRoll,
		TEXT("ESQUIVA Y VOLTERETA"),
		TEXT("Pulsa [Z] para esquiva corta o doble pulsación [Z] para voltereta ante ataques rojos"), TEXT("Z"),
		TEXT("Pulsa [B] para esquiva corta o doble pulsación [B] para voltereta ante ataques rojos"), TEXT("B"),
		TEXT("Pulsa [○] para esquiva corta o doble pulsación [○] para voltereta ante ataques rojos"), TEXT("○"),
		false, false, true, 6.5f, EKeys::Z, EKeys::Gamepad_FaceButton_Right);

	RegisterPrompt(ETutorialEvent::ForcePush,
		TEXT("EMPUJÓN DE LA FUERZA"),
		TEXT("Presiona [2] para lanzar un Empujón de la Fuerza y desestabilizar enemigos"), TEXT("2"),
		TEXT("Presiona [RT] para lanzar un Empujón de la Fuerza y desestabilizar enemigos"), TEXT("RT"),
		TEXT("Presiona [R2] para lanzar un Empujón de la Fuerza y desestabilizar enemigos"), TEXT("R2"),
		true, false, true, 7.0f, EKeys::Two, EKeys::Gamepad_RightTrigger);

	RegisterPrompt(ETutorialEvent::ForcePull,
		TEXT("ATRACCIÓN DE LA FUERZA"),
		TEXT("Mantén [3] para atraer enemigos, cuerdas o mecanismos hacia ti"), TEXT("3"),
		TEXT("Mantén [LT] para atraer enemigos, cuerdas o mecanismos hacia ti"), TEXT("LT"),
		TEXT("Mantén [L2] para atraer enemigos, cuerdas o mecanismos hacia ti"), TEXT("L2"),
		true, false, true, 7.0f, EKeys::Three, EKeys::Gamepad_LeftTrigger);

	RegisterPrompt(ETutorialEvent::ForceSlow,
		TEXT("ESTASIS DE LA FUERZA"),
		TEXT("Presiona [4] para ralentizar el tiempo alrededor de enemigos y proyectiles"), TEXT("4"),
		TEXT("Presiona [RB] para ralentizar el tiempo alrededor de enemigos y proyectiles"), TEXT("RB"),
		TEXT("Presiona [R1] para ralentizar el tiempo alrededor de enemigos y proyectiles"), TEXT("R1"),
		true, false, true, 7.0f, EKeys::Four, EKeys::Gamepad_RightShoulder);

	RegisterPrompt(ETutorialEvent::ForceSlam,
		TEXT("IMPACTO DE LA FUERZA"),
		TEXT("Presiona [5] para estrellar enemigos y estructuras contra el suelo"), TEXT("5"),
		TEXT("Presiona [RB + A] para estrellar enemigos y estructuras contra el suelo"), TEXT("RB+A"),
		TEXT("Presiona [R1 + ✕] para estrellar enemigos y estructuras contra el suelo"), TEXT("R1+✕"),
		false, false, true, 6.5f, EKeys::Five, EKeys::Gamepad_RightShoulder);

	RegisterPrompt(ETutorialEvent::MountSummonAndRide,
		TEXT("MONTURA DISPONIBLE"),
		TEXT("Presiona [E] para subir a la montura y recorrer el terreno a gran velocidad"), TEXT("E"),
		TEXT("Presiona [Y] para subir a la montura y recorrer el terreno a gran velocidad"), TEXT("Y"),
		TEXT("Presiona [△] para subir a la montura y recorrer el terreno a gran velocidad"), TEXT("△"),
		false, false, true, 6.5f, EKeys::E, EKeys::Gamepad_FaceButton_Top);

	RegisterPrompt(ETutorialEvent::MountBoost,
		TEXT("IMPULSO DE MONTURA"),
		TEXT("Mantén [Shift] para activar el galope rápido o turbo del speeder repulsor"), TEXT("SHIFT"),
		TEXT("Mantén [RT] para activar el galope rápido o turbo del speeder repulsor"), TEXT("RT"),
		TEXT("Mantén [R2] para activar el galope rápido o turbo del speeder repulsor"), TEXT("R2"),
		false, false, true, 5.5f, EKeys::LeftShift, EKeys::Gamepad_RightTrigger);

	RegisterPrompt(ETutorialEvent::WallRun,
		TEXT("CORRER POR LA PARED"),
		TEXT("Salta con [Espacio] en ángulo hacia muros marcados para correr por la pared"), TEXT("SPACE"),
		TEXT("Salta con [A] en ángulo hacia muros marcados para correr por la pared"), TEXT("A"),
		TEXT("Salta con [✕] en ángulo hacia muros marcados para correr por la pared"), TEXT("✕"),
		false, false, true, 6.5f, EKeys::SpaceBar, EKeys::Gamepad_FaceButton_Bottom);

	RegisterPrompt(ETutorialEvent::GrappleAndClimb,
		TEXT("GANCHO Y ESCALADA"),
		TEXT("Presiona [E] en el aire hacia anclajes iluminados para impulsarte con el gancho"), TEXT("E"),
		TEXT("Presiona [LT] en el aire hacia anclajes iluminados para impulsarte con el gancho"), TEXT("LT"),
		TEXT("Presiona [L2] en el aire hacia anclajes iluminados para impulsarte con el gancho"), TEXT("L2"),
		false, false, true, 6.0f, EKeys::E, EKeys::Gamepad_LeftTrigger);

	RegisterPrompt(ETutorialEvent::StanceSwitch,
		TEXT("CAMBIO DE POSTURA"),
		TEXT("Presiona [C] o [V] para alternar instantáneamente entre tus posturas de sable"), TEXT("C / V"),
		TEXT("Presiona [D-Pad Izq / Der] para alternar entre tus posturas de sable"), TEXT("D-PAD"),
		TEXT("Presiona [Cruceta Izq / Der] para alternar entre tus posturas de sable"), TEXT("D-PAD"),
		false, false, true, 6.0f, EKeys::C, EKeys::Gamepad_DPad_Right);

	RegisterPrompt(ETutorialEvent::SkillTreeUnlock,
		TEXT("PUNTO DE HABILIDAD DISPONIBLE"),
		TEXT("Medita o presiona [Tab] para desbloquear técnicas en el Árbol de Habilidades"), TEXT("TAB"),
		TEXT("Medita o presiona [View] para desbloquear técnicas en el Árbol de Habilidades"), TEXT("VIEW"),
		TEXT("Medita o presiona [Touchpad] para desbloquear técnicas en el Árbol de Habilidades"), TEXT("PAD"),
		false, false, false, 6.0f, EKeys::Tab, EKeys::Gamepad_Special_Left);

	RegisterPrompt(ETutorialEvent::HolomapOpen,
		TEXT("MAPA HOLOGRÁFICO 3D"),
		TEXT("Presiona [M] para proyectar el Mapa Holográfico 3D y revisar rutas bloqueadas"), TEXT("M"),
		TEXT("Presiona [View] para proyectar el Mapa Holográfico 3D y revisar rutas bloqueadas"), TEXT("VIEW"),
		TEXT("Presiona [Touchpad] para proyectar el Mapa Holográfico 3D y revisar rutas bloqueadas"), TEXT("PAD"),
		false, false, true, 6.0f, EKeys::M, EKeys::Gamepad_Special_Left);

	RegisterPrompt(ETutorialEvent::MeditationPoint,
		TEXT("PUNTO DE MEDITACIÓN"),
		TEXT("Presiona [E] para meditar, guardar progreso, descansar o mejorar habilidades"), TEXT("E"),
		TEXT("Presiona [Y] para meditar, guardar progreso, descansar o mejorar habilidades"), TEXT("Y"),
		TEXT("Presiona [△] para meditar, guardar progreso, descansar o mejorar habilidades"), TEXT("△"),
		false, false, true, 6.5f, EKeys::E, EKeys::Gamepad_FaceButton_Top);
}
