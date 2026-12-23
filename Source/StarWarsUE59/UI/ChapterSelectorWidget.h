#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UI/StarWarsGameInstance.h"
#include "ChapterSelectorWidget.generated.h"

class UButton;
class UTextBlock;
class UImage;
class UPanelWidget;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnChapterCardAction, int32, ChapterIndex);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnChapterSelectorBackRequested);

/**
 * Individual chapter card widget rendered for each of the 10 unlocked chapters.
 * Displays ChapterIndex, LevelName, PlanetName, Biome, Mount badge, and Unlocked status.
 */
UCLASS(Blueprintable)
class STARWARSUE59_API UChapterCardWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeConstruct() override;

	/** Populates the card visual fields from chapter metadata */
	UFUNCTION(BlueprintCallable, Category = "StarWars|ChapterSelector")
	void SetupCard(const FChapterLevelData& InChapterData);

	UFUNCTION(BlueprintPure, Category = "StarWars|ChapterSelector")
	int32 GetChapterIndex() const { return ChapterData.ChapterIndex; }

	UFUNCTION(BlueprintPure, Category = "StarWars|ChapterSelector")
	const FChapterLevelData& GetChapterData() const { return ChapterData; }

	static FText GetMountDisplayLabel(EChapterMountType MountType);

public:
	UPROPERTY(BlueprintAssignable, Category = "StarWars|ChapterSelector")
	FOnChapterCardAction OnChapterClicked;

	UPROPERTY(BlueprintAssignable, Category = "StarWars|ChapterSelector")
	FOnChapterCardAction OnChapterHovered;

protected:
	UFUNCTION()
	void HandleCardButtonClicked();

	UFUNCTION()
	void HandleCardButtonHovered();

protected:
	UPROPERTY(BlueprintReadOnly, Category = "StarWars|ChapterSelector")
	FChapterLevelData ChapterData;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UButton> Btn_SelectChapter;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> Txt_ChapterNumber;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> Txt_LevelName;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> Txt_PlanetAndBiome;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> Txt_MountBadge;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> Txt_UnlockStatus;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UImage> Img_Thumbnail;
};

/**
 * Direct Chapter Selector Widget (Levels 1 to 10):
 * - Dynamically builds 10 chapter cards from UStarWarsGameInstance::GetAllChapters()
 * - Every chapter (1..10) is unlocked from the start (bAlwaysUnlocked = true)
 * - Displays full planet, biome, mount type, abilities, and synopsis preview on hover/select
 * - Includes direct quick-jump hooks for Nivel 1, Nivel 5, and Nivel 10 QA/inspection
 * - Calls UStarWarsGameInstance::LoadChapterDirectly(ChapterIndex)
 */
UCLASS(Abstract, Blueprintable)
class STARWARSUE59_API UChapterSelectorWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeConstruct() override;

	/** Dynamically generates all 10 chapter cards (Nivel 1 to Nivel 10) */
	UFUNCTION(BlueprintCallable, Category = "StarWars|ChapterSelector")
	void PopulateChapters();

	/** Updates the right-side hero briefing panel for the hovered/selected chapter */
	UFUNCTION(BlueprintCallable, Category = "StarWars|ChapterSelector")
	void PreviewChapter(int32 ChapterIndex);

	/** Launches a chapter directly via UStarWarsGameInstance::LoadChapterDirectly */
	UFUNCTION(BlueprintCallable, Category = "StarWars|ChapterSelector")
	void LaunchChapter(int32 ChapterIndex);

public:
	UPROPERTY(BlueprintAssignable, Category = "StarWars|ChapterSelector")
	FOnChapterSelectorBackRequested OnBackRequested;

protected:
	UFUNCTION()
	void HandleCardSelected(int32 ChapterIndex);

	UFUNCTION()
	void HandleCardHovered(int32 ChapterIndex);

	UFUNCTION()
	void HandleBackClicked();

	UFUNCTION()
	void HandleQuickJumpLevel1();

	UFUNCTION()
	void HandleQuickJumpLevel5();

	UFUNCTION()
	void HandleQuickJumpLevel10();

	UFUNCTION()
	void HandleLaunchPreviewedChapter();

protected:
	/** Panel container (ScrollBox, VerticalBox, WrapBox, or UniformGridPanel) hosting the 10 cards */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UPanelWidget> Container_ChapterList;

	/** Widget Blueprint class used for each generated chapter card */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "StarWars|ChapterSelector")
	TSubclassOf<UChapterCardWidget> ChapterCardClass;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UButton> Btn_Back;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UButton> Btn_LaunchSelected;

	// Optional QA/Inspection quick-jump buttons for Level 1, Level 5, and Level 10
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UButton> Btn_QuickJumpCh01;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UButton> Btn_QuickJumpCh05;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UButton> Btn_QuickJumpCh10;

	// Hero Preview Panel widgets
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> Txt_PreviewChapterTitle;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> Txt_PreviewPlanet;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> Txt_PreviewBiome;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> Txt_PreviewMount;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> Txt_PreviewSynopsis;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> Txt_PreviewAbilities;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UImage> Img_PreviewBanner;

private:
	UPROPERTY(Transient)
	TArray<TObjectPtr<UChapterCardWidget>> SpawnedCards;

	int32 SelectedChapterIndex = 1;
};
