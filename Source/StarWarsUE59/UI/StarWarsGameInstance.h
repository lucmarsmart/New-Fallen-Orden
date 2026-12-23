#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "GameFramework/SaveGame.h"
#include "Framework/Application/IInputProcessor.h"
#include "StarWarsGameInstance.generated.h"

class UTexture2D;

/** Active input device detected dynamically via Slate IInputProcessor */
UENUM(BlueprintType)
enum class EInputDeviceType : uint8
{
	KeyboardMouse	UMETA(DisplayName = "Keyboard & Mouse"),
	GamepadXbox		UMETA(DisplayName = "Xbox Controller"),
	GamepadDualSense UMETA(DisplayName = "DualSense Controller"),
	GamepadGeneric	UMETA(DisplayName = "Generic Gamepad")
};

/** Primary traversal mount available in a given chapter */
UENUM(BlueprintType)
enum class EChapterMountType : uint8
{
	None				UMETA(DisplayName = "A pie (Sin montura)"),
	BiologicalCreature	UMETA(DisplayName = "Montura Biológica"),
	RepulsorSpeeder		UMETA(DisplayName = "Speeder Repulsor"),
	Both				UMETA(DisplayName = "Biológica y Speeder")
};

/** Lightsaber stance identifier mirrored for minimalist HUD display */
UENUM(BlueprintType)
enum class ESaberStanceUI : uint8
{
	Single			UMETA(DisplayName = "Hoja Simple"),
	DoubleBladed	UMETA(DisplayName = "Doble Hoja"),
	DualWield		UMETA(DisplayName = "Doble Sable"),
	Crossguard		UMETA(DisplayName = "Guarda Cruzada")
};

/** Metadata describing each of the 10 linear chapters (all unlocked from start for direct jump) */
USTRUCT(BlueprintType)
struct STARWARSUE59_API FChapterLevelData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Chapter")
	int32 ChapterIndex = 1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Chapter")
	FText LevelName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Chapter")
	FText PlanetName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Chapter")
	FText BiomeDescription;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Chapter")
	FName MapPath = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Chapter")
	EChapterMountType DefaultMountType = EChapterMountType::None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Chapter")
	FName SpawnTag = FName("Start_Chapter");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Chapter")
	FText BriefingSynopsis;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Chapter")
	TArray<FName> UnlockedAbilities;

	/** Mandatory AAA QA & Player freedom rule: all 10 chapters are unlocked from the first boot */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Chapter")
	bool bAlwaysUnlocked = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Chapter")
	TSoftObjectPtr<UTexture2D> PreviewThumbnail;
};

/** Persistent user settings for audio, graphics, accessibility, and onboarding */
USTRUCT(BlueprintType)
struct STARWARSUE59_API FStarWarsUserSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio")
	float MasterVolume = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio")
	float MusicVolume = 0.85f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio")
	float SFXVolume = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio")
	float VoiceVolume = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Graphics")
	bool bEnableHardwareRayTracing = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Accessibility")
	bool bEnableSubtitles = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Onboarding")
	bool bEnableTacticalTutorialSlowMo = true;

	/** 0 = Historia, 1 = Caballero Jedi, 2 = Maestro Jedi, 3 = Gran Maestro */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Gameplay")
	int32 DifficultyTier = 1;
};

/** SaveGame object storing campaign progress, skill unlocks, and completed diegetic tutorials */
UCLASS(BlueprintType)
class STARWARSUE59_API UStarWarsSaveGame : public USaveGame
{
	GENERATED_BODY()

public:
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Save")
	FString SaveSlotName = TEXT("StarWarsCampaign_Slot0");

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Save")
	int32 UserIndex = 0;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Progress")
	int32 LastPlayedChapter = 1;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Progress")
	TArray<int32> CompletedChapters;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Progression")
	int32 AvailableSkillPoints = 0;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Progression")
	TArray<FName> UnlockedSkillIds;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Onboarding")
	TArray<FName> CompletedTutorialEvents;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "World")
	FTransform LastMeditationTransform = FTransform::Identity;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Meta")
	FDateTime LastSavedTimestamp;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Settings")
	FStarWarsUserSettings UserSettings;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnInputDeviceChanged, EInputDeviceType, NewInputDevice);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnChapterLoadStarted, int32, ChapterNumber, const FChapterLevelData&, ChapterData);

class UStarWarsGameInstance;

/**
 * Slate input preprocessor that detects real-time switching between Keyboard+Mouse and Gamepad
 * without requiring polling or overriding player input mappings.
 */
class FStarWarsInputDeviceDetector : public IInputProcessor
{
public:
	explicit FStarWarsInputDeviceDetector(UStarWarsGameInstance* InOwner);
	virtual ~FStarWarsInputDeviceDetector() override = default;

	virtual void Tick(const float DeltaTime, FSlateApplication& SlateApp, TSharedRef<ICursor> Cursor) override {}
	virtual bool HandleKeyDownEvent(FSlateApplication& SlateApp, const FKeyEvent& InKeyEvent) override;
	virtual bool HandleAnalogInputEvent(FSlateApplication& SlateApp, const FAnalogInputEvent& InAnalogInputEvent) override;
	virtual bool HandleMouseMoveEvent(FSlateApplication& SlateApp, const FPointerEvent& MouseEvent) override;
	virtual bool HandleMouseButtonDownEvent(FSlateApplication& SlateApp, const FPointerEvent& MouseEvent) override;

private:
	TWeakObjectPtr<UStarWarsGameInstance> OwnerGameInstance;
	float AnalogDeadzone = 0.25f;
	float MouseMoveThresholdSq = 9.0f;
};

/**
 * Core GameInstance for StarWarsUE59:
 * - Hosts the 10-chapter catalog (all unlocked from start for direct testing/jumping to Level 1..10)
 * - Synchronizes with Data/Levels_1_To_10.json when available
 * - Manages SaveGame lifecycle, StartNewGame, ContinueGame, LoadChapterDirectly
 * - Broadcasts live Input Device changes (KBM vs Gamepad) to all UMG/Diegetic widgets
 */
UCLASS(Blueprintable)
class STARWARSUE59_API UStarWarsGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	UStarWarsGameInstance();

	virtual void Init() override;
	virtual void Shutdown() override;

	/** Loads any chapter 1..10 directly without requiring prior chapter completion */
	UFUNCTION(BlueprintCallable, Category = "StarWars|Chapters")
	bool LoadChapterDirectly(int32 ChapterNumber);

	/** Resets campaign save progress and launches Chapter 1 while keeping Chapter Selector 1..10 unlocked */
	UFUNCTION(BlueprintCallable, Category = "StarWars|Campaign")
	void StartNewGame();

	/** Resumes the last saved chapter from SaveGame */
	UFUNCTION(BlueprintCallable, Category = "StarWars|Campaign")
	bool ContinueGame();

	/** Returns cleanly to the live-rendered Main Menu map */
	UFUNCTION(BlueprintCallable, Category = "StarWars|Campaign")
	void ReturnToMainMenu();

	/** Returns true if a valid campaign save slot exists on disk */
	UFUNCTION(BlueprintPure, Category = "StarWars|Save")
	bool HasSaveGame() const;

	/** Saves current campaign & settings state to disk */
	UFUNCTION(BlueprintCallable, Category = "StarWars|Save")
	bool SaveProgress();

	/** Loads existing SaveGame or creates a default instance in memory */
	UFUNCTION(BlueprintCallable, Category = "StarWars|Save")
	UStarWarsSaveGame* LoadOrCreateSaveGame();

	/** Records a completed tutorial event so it does not repeat unnecessarily */
	UFUNCTION(BlueprintCallable, Category = "StarWars|Onboarding")
	void MarkTutorialCompleted(FName TutorialId);

	UFUNCTION(BlueprintPure, Category = "StarWars|Onboarding")
	bool IsTutorialCompleted(FName TutorialId) const;

	/** Retrieves metadata for a chapter in range [1..10] */
	UFUNCTION(BlueprintPure, Category = "StarWars|Chapters")
	bool GetChapterData(int32 ChapterNumber, FChapterLevelData& OutData) const;

	/** Returns the full 10-chapter catalog */
	UFUNCTION(BlueprintPure, Category = "StarWars|Chapters")
	const TArray<FChapterLevelData>& GetAllChapters() const { return ChapterCatalog; }

	/** Current chapter index active in play (1..10) */
	UFUNCTION(BlueprintPure, Category = "StarWars|Chapters")
	int32 GetCurrentChapterIndex() const { return CurrentChapterIndex; }

	/** Active spawn tag passed to the level GameMode on travel */
	UFUNCTION(BlueprintPure, Category = "StarWars|Chapters")
	FName GetActiveSpawnTag() const { return ActiveSpawnTag; }

	/** Current detected input device (KBM or Gamepad) */
	UFUNCTION(BlueprintPure, Category = "StarWars|Input")
	EInputDeviceType GetCurrentInputDevice() const { return CurrentInputDevice; }

	UFUNCTION(BlueprintPure, Category = "StarWars|Input")
	bool IsUsingGamepad() const { return CurrentInputDevice != EInputDeviceType::KeyboardMouse; }

	/** Called internally by Slate preprocessor or manually for testing */
	UFUNCTION(BlueprintCallable, Category = "StarWars|Input")
	void SetInputDevice(EInputDeviceType NewDevice);

	/** Access active SaveGame object */
	UFUNCTION(BlueprintPure, Category = "StarWars|Save")
	UStarWarsSaveGame* GetActiveSaveGame() const { return ActiveSaveGame; }

	/** Updates and persists user settings */
	UFUNCTION(BlueprintCallable, Category = "StarWars|Settings")
	void ApplyAndSaveUserSettings(const FStarWarsUserSettings& NewSettings);

public:
	UPROPERTY(BlueprintAssignable, Category = "StarWars|Input")
	FOnInputDeviceChanged OnInputDeviceChanged;

	UPROPERTY(BlueprintAssignable, Category = "StarWars|Chapters")
	FOnChapterLoadStarted OnChapterLoadStarted;

protected:
	/** Populates the default 10-chapter catalog so the game is self-contained even before JSON override */
	void PopulateDefaultChapterCatalog();

	/** Attempts to synchronize chapter metadata from Data/Levels_1_To_10.json if present */
	void TryLoadChapterCatalogFromJson();

	static EChapterMountType ParseMountTypeFromString(const FString& MountString);

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "StarWars|Chapters")
	TArray<FChapterLevelData> ChapterCatalog;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "StarWars|Maps")
	FName MainMenuMapPath = FName(TEXT("/Game/Maps/L00_MainMenu_Sanctuary"));

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "StarWars|Save")
	FString DefaultSaveSlotName = TEXT("StarWarsCampaign_Slot0");

	UPROPERTY(BlueprintReadOnly, Category = "StarWars|Save")
	TObjectPtr<UStarWarsSaveGame> ActiveSaveGame;

	UPROPERTY(BlueprintReadOnly, Category = "StarWars|Chapters")
	int32 CurrentChapterIndex = 1;

	UPROPERTY(BlueprintReadOnly, Category = "StarWars|Chapters")
	FName ActiveSpawnTag = NAME_None;

	UPROPERTY(BlueprintReadOnly, Category = "StarWars|Input")
	EInputDeviceType CurrentInputDevice = EInputDeviceType::KeyboardMouse;

private:
	TSharedPtr<FStarWarsInputDeviceDetector> InputDeviceDetector;
};
