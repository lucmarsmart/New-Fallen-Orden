#include "UI/ChapterSelectorWidget.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Components/Image.h"
#include "Components/PanelWidget.h"
#include "Blueprint/WidgetTree.h"
#include "Engine/Texture2D.h"

// ============================================================================
// UChapterCardWidget
// ============================================================================

void UChapterCardWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (Btn_SelectChapter)
	{
		Btn_SelectChapter->OnClicked.RemoveAll(this);
		Btn_SelectChapter->OnHovered.RemoveAll(this);
		Btn_SelectChapter->OnClicked.AddDynamic(this, &UChapterCardWidget::HandleCardButtonClicked);
		Btn_SelectChapter->OnHovered.AddDynamic(this, &UChapterCardWidget::HandleCardButtonHovered);
	}
}

void UChapterCardWidget::SetupCard(const FChapterLevelData& InChapterData)
{
	ChapterData = InChapterData;

	// Programmatic fallback if spawned without a UMG Blueprint layout
	if (!Btn_SelectChapter && WidgetTree)
	{
		Btn_SelectChapter = WidgetTree->ConstructWidget<UButton>(UButton::StaticClass(), TEXT("Auto_BtnSelectChapter"));
		Txt_LevelName = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("Auto_TxtLevelName"));
		if (Btn_SelectChapter && Txt_LevelName)
		{
			Btn_SelectChapter->AddChild(Txt_LevelName);
			WidgetTree->RootWidget = Btn_SelectChapter;
			Btn_SelectChapter->OnClicked.AddDynamic(this, &UChapterCardWidget::HandleCardButtonClicked);
			Btn_SelectChapter->OnHovered.AddDynamic(this, &UChapterCardWidget::HandleCardButtonHovered);
		}
	}

	if (Txt_ChapterNumber)
	{
		Txt_ChapterNumber->SetText(FText::FromString(FString::Printf(TEXT("NIVEL %02d"), ChapterData.ChapterIndex)));
	}

	if (Txt_LevelName)
	{
		if (Txt_ChapterNumber)
		{
			Txt_LevelName->SetText(ChapterData.LevelName);
		}
		else
		{
			Txt_LevelName->SetText(FText::FromString(FString::Printf(
				TEXT("NIVEL %02d — %s (%s)"),
				ChapterData.ChapterIndex,
				*ChapterData.LevelName.ToString(),
				*ChapterData.PlanetName.ToString())));
		}
	}

	if (Txt_PlanetAndBiome)
	{
		Txt_PlanetAndBiome->SetText(FText::Format(
			NSLOCTEXT("StarWarsUI", "PlanetBiomeFmt", "{0}  •  {1}"),
			ChapterData.PlanetName,
			ChapterData.BiomeDescription));
	}

	if (Txt_MountBadge)
	{
		Txt_MountBadge->SetText(GetMountDisplayLabel(ChapterData.DefaultMountType));
	}

	if (Txt_UnlockStatus)
	{
		Txt_UnlockStatus->SetText(ChapterData.bAlwaysUnlocked
			? NSLOCTEXT("StarWarsUI", "UnlockedTag", "ACCESO DIRECTO")
			: NSLOCTEXT("StarWarsUI", "LockedTag", "BLOQUEADO"));
	}

	if (Img_Thumbnail && !ChapterData.PreviewThumbnail.IsNull())
	{
		if (UTexture2D* LoadedTex = ChapterData.PreviewThumbnail.LoadSynchronous())
		{
			Img_Thumbnail->SetBrushFromTexture(LoadedTex, false);
		}
	}

	if (Btn_SelectChapter)
	{
		Btn_SelectChapter->SetIsEnabled(ChapterData.bAlwaysUnlocked);
	}
}

FText UChapterCardWidget::GetMountDisplayLabel(EChapterMountType MountType)
{
	switch (MountType)
	{
	case EChapterMountType::BiologicalCreature:
		return NSLOCTEXT("StarWarsUI", "MountBio", "Montura Biológica");
	case EChapterMountType::RepulsorSpeeder:
		return NSLOCTEXT("StarWarsUI", "MountSpeeder", "Speeder Repulsor");
	case EChapterMountType::Both:
		return NSLOCTEXT("StarWarsUI", "MountBoth", "Montura Biológica + Speeder");
	case EChapterMountType::None:
	default:
		return NSLOCTEXT("StarWarsUI", "MountNone", "Exploración a pie / Parkour");
	}
}

void UChapterCardWidget::HandleCardButtonClicked()
{
	OnChapterClicked.Broadcast(ChapterData.ChapterIndex);
}

void UChapterCardWidget::HandleCardButtonHovered()
{
	OnChapterHovered.Broadcast(ChapterData.ChapterIndex);
}

// ============================================================================
// UChapterSelectorWidget
// ============================================================================

void UChapterSelectorWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (Btn_Back)
	{
		Btn_Back->OnClicked.RemoveAll(this);
		Btn_Back->OnClicked.AddDynamic(this, &UChapterSelectorWidget::HandleBackClicked);
	}
	if (Btn_LaunchSelected)
	{
		Btn_LaunchSelected->OnClicked.RemoveAll(this);
		Btn_LaunchSelected->OnClicked.AddDynamic(this, &UChapterSelectorWidget::HandleLaunchPreviewedChapter);
	}
	if (Btn_QuickJumpCh01)
	{
		Btn_QuickJumpCh01->OnClicked.RemoveAll(this);
		Btn_QuickJumpCh01->OnClicked.AddDynamic(this, &UChapterSelectorWidget::HandleQuickJumpLevel1);
	}
	if (Btn_QuickJumpCh05)
	{
		Btn_QuickJumpCh05->OnClicked.RemoveAll(this);
		Btn_QuickJumpCh05->OnClicked.AddDynamic(this, &UChapterSelectorWidget::HandleQuickJumpLevel5);
	}
	if (Btn_QuickJumpCh10)
	{
		Btn_QuickJumpCh10->OnClicked.RemoveAll(this);
		Btn_QuickJumpCh10->OnClicked.AddDynamic(this, &UChapterSelectorWidget::HandleQuickJumpLevel10);
	}

	PopulateChapters();
}

void UChapterSelectorWidget::PopulateChapters()
{
	if (!Container_ChapterList)
	{
		return;
	}

	UStarWarsGameInstance* GI = Cast<UStarWarsGameInstance>(GetGameInstance());
	if (!GI)
	{
		return;
	}

	Container_ChapterList->ClearChildren();
	SpawnedCards.Empty(10);

	TSubclassOf<UChapterCardWidget> CardClassToUse = ChapterCardClass ? ChapterCardClass : TSubclassOf<UChapterCardWidget>(UChapterCardWidget::StaticClass());

	const TArray<FChapterLevelData>& Chapters = GI->GetAllChapters();
	for (const FChapterLevelData& Chapter : Chapters)
	{
		UChapterCardWidget* Card = CreateWidget<UChapterCardWidget>(GetOwningPlayer(), CardClassToUse);
		if (!Card)
		{
			continue;
		}

		Card->SetupCard(Chapter);
		Card->OnChapterClicked.AddDynamic(this, &UChapterSelectorWidget::HandleCardSelected);
		Card->OnChapterHovered.AddDynamic(this, &UChapterSelectorWidget::HandleCardHovered);

		Container_ChapterList->AddChild(Card);
		SpawnedCards.Add(Card);
	}

	if (Chapters.Num() > 0)
	{
		PreviewChapter(Chapters[0].ChapterIndex);
	}
}

void UChapterSelectorWidget::PreviewChapter(int32 ChapterIndex)
{
	UStarWarsGameInstance* GI = Cast<UStarWarsGameInstance>(GetGameInstance());
	if (!GI)
	{
		return;
	}

	FChapterLevelData Data;
	if (!GI->GetChapterData(ChapterIndex, Data))
	{
		return;
	}

	SelectedChapterIndex = Data.ChapterIndex;

	if (Txt_PreviewChapterTitle)
	{
		Txt_PreviewChapterTitle->SetText(FText::FromString(FString::Printf(
			TEXT("CAPÍTULO %02d: %s"),
			Data.ChapterIndex,
			*Data.LevelName.ToString())));
	}

	if (Txt_PreviewPlanet)
	{
		Txt_PreviewPlanet->SetText(Data.PlanetName);
	}

	if (Txt_PreviewBiome)
	{
		Txt_PreviewBiome->SetText(Data.BiomeDescription);
	}

	if (Txt_PreviewMount)
	{
		Txt_PreviewMount->SetText(UChapterCardWidget::GetMountDisplayLabel(Data.DefaultMountType));
	}

	if (Txt_PreviewSynopsis)
	{
		Txt_PreviewSynopsis->SetText(Data.BriefingSynopsis);
	}

	if (Txt_PreviewAbilities)
	{
		TArray<FString> AbilityNames;
		for (const FName& Ability : Data.UnlockedAbilities)
		{
			AbilityNames.Add(Ability.ToString());
		}
		Txt_PreviewAbilities->SetText(FText::FromString(FString::Join(AbilityNames, TEXT("  •  "))));
	}

	if (Img_PreviewBanner && !Data.PreviewThumbnail.IsNull())
	{
		if (UTexture2D* BannerTex = Data.PreviewThumbnail.LoadSynchronous())
		{
			Img_PreviewBanner->SetBrushFromTexture(BannerTex, false);
		}
	}
}

void UChapterSelectorWidget::LaunchChapter(int32 ChapterIndex)
{
	if (UStarWarsGameInstance* GI = Cast<UStarWarsGameInstance>(GetGameInstance()))
	{
		GI->LoadChapterDirectly(ChapterIndex);
	}
}

void UChapterSelectorWidget::HandleCardSelected(int32 ChapterIndex)
{
	LaunchChapter(ChapterIndex);
}

void UChapterSelectorWidget::HandleCardHovered(int32 ChapterIndex)
{
	PreviewChapter(ChapterIndex);
}

void UChapterSelectorWidget::HandleBackClicked()
{
	OnBackRequested.Broadcast();
}

void UChapterSelectorWidget::HandleQuickJumpLevel1()
{
	LaunchChapter(1);
}

void UChapterSelectorWidget::HandleQuickJumpLevel5()
{
	LaunchChapter(5);
}

void UChapterSelectorWidget::HandleQuickJumpLevel10()
{
	LaunchChapter(10);
}

void UChapterSelectorWidget::HandleLaunchPreviewedChapter()
{
	LaunchChapter(SelectedChapterIndex);
}
