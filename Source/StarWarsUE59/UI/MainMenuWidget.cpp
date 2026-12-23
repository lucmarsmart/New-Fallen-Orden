#include "UI/MainMenuWidget.h"
#include "UI/ChapterSelectorWidget.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Components/WidgetSwitcher.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Camera/CameraActor.h"
#include "GameFramework/PlayerController.h"
#include "TimerManager.h"

void UMainMenuWidget::NativeConstruct()
{
	Super::NativeConstruct();

	CachedGameInstance = Cast<UStarWarsGameInstance>(GetGameInstance());

	if (Btn_NewGame)
	{
		Btn_NewGame->OnClicked.AddDynamic(this, &UMainMenuWidget::HandleNewGameClicked);
	}
	if (Btn_Continue)
	{
		Btn_Continue->OnClicked.AddDynamic(this, &UMainMenuWidget::HandleContinueClicked);
	}
	if (Btn_ChapterSelector)
	{
		Btn_ChapterSelector->OnClicked.AddDynamic(this, &UMainMenuWidget::HandleChapterSelectorClicked);
	}
	if (Btn_Options)
	{
		Btn_Options->OnClicked.AddDynamic(this, &UMainMenuWidget::HandleOptionsClicked);
	}
	if (Btn_Quit)
	{
		Btn_Quit->OnClicked.AddDynamic(this, &UMainMenuWidget::HandleQuitClicked);
	}

	if (ChapterSelectorPanel)
	{
		ChapterSelectorPanel->OnBackRequested.AddDynamic(this, &UMainMenuWidget::ReturnToRootMenu);
	}

	if (CachedGameInstance.IsValid())
	{
		CachedGameInstance->OnInputDeviceChanged.AddDynamic(this, &UMainMenuWidget::HandleInputDeviceChanged);
		UpdateInputHintBar(CachedGameInstance->GetCurrentInputDevice());
	}

	// Configure UI input mode with visible cursor on KBM and focusable widgets for Gamepad
	if (APlayerController* PC = GetOwningPlayer())
	{
		FInputModeUIOnly InputMode;
		InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
		PC->SetInputMode(InputMode);
		PC->bShowMouseCursor = !CachedGameInstance.IsValid() || !CachedGameInstance->IsUsingGamepad();
	}

	RefreshMenuState();
	TransitionMenuCamera(EMainMenuCameraTarget::Overview, 0.0f);

	if (Anim_MenuFadeIn)
	{
		PlayAnimation(Anim_MenuFadeIn);
	}
}

void UMainMenuWidget::NativeDestruct()
{
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(StartGameTransitionTimer);
	}

	if (CachedGameInstance.IsValid())
	{
		CachedGameInstance->OnInputDeviceChanged.RemoveDynamic(this, &UMainMenuWidget::HandleInputDeviceChanged);
	}

	Super::NativeDestruct();
}

void UMainMenuWidget::RefreshMenuState()
{
	const bool bHasSave = CachedGameInstance.IsValid() && CachedGameInstance->HasSaveGame();

	if (Btn_Continue)
	{
		Btn_Continue->SetIsEnabled(bHasSave);
		Btn_Continue->SetRenderOpacity(bHasSave ? 1.0f : 0.42f);
	}

	if (Txt_ContinueSubtitle)
	{
		if (bHasSave && CachedGameInstance->GetActiveSaveGame())
		{
			const int32 LastChapter = CachedGameInstance->GetActiveSaveGame()->LastPlayedChapter;
			FChapterLevelData ChapterData;
			if (CachedGameInstance->GetChapterData(LastChapter, ChapterData))
			{
				Txt_ContinueSubtitle->SetText(FText::Format(
					NSLOCTEXT("StarWarsUI", "ContinueChapterFmt", "Capítulo {0}: {1} ({2})"),
					FText::AsNumber(ChapterData.ChapterIndex),
					ChapterData.LevelName,
					ChapterData.PlanetName));
			}
		}
		else
		{
			Txt_ContinueSubtitle->SetText(NSLOCTEXT("StarWarsUI", "NoSaveData", "Sin partida guardada"));
		}
	}

	// Set initial keyboard/gamepad focus cleanly
	if (bHasSave && Btn_Continue)
	{
		Btn_Continue->SetKeyboardFocus();
	}
	else if (Btn_NewGame)
	{
		Btn_NewGame->SetKeyboardFocus();
	}
}

void UMainMenuWidget::TransitionMenuCamera(EMainMenuCameraTarget TargetPreset, float BlendTime)
{
	OnCameraTransitionRequested.Broadcast(TargetPreset);

	UWorld* World = GetWorld();
	APlayerController* PC = GetOwningPlayer();
	if (!World || !PC)
	{
		return;
	}

	const FName TargetTag = GetCameraTagForPreset(TargetPreset);
	TArray<AActor*> TaggedCameras;
	UGameplayStatics::GetAllActorsWithTag(World, TargetTag, TaggedCameras);

	if (TaggedCameras.Num() > 0 && TaggedCameras[0])
	{
		PC->SetViewTargetWithBlend(
			TaggedCameras[0],
			BlendTime,
			EViewTargetBlendFunction::VTBlend_Cubic,
			2.0f,
			true);
	}
}

void UMainMenuWidget::ReturnToRootMenu()
{
	if (WidgetSwitcher_SubMenus && RootMenuPanel)
	{
		WidgetSwitcher_SubMenus->SetActiveWidget(RootMenuPanel);
	}

	TransitionMenuCamera(EMainMenuCameraTarget::Overview, DefaultCameraBlendTime);
	RefreshMenuState();
}

void UMainMenuWidget::HandleNewGameClicked()
{
	if (!CachedGameInstance.IsValid())
	{
		return;
	}

	TransitionMenuCamera(EMainMenuCameraTarget::StartingGame, 0.75f);

	// Brief cinematic push-in before opening Chapter 1
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().SetTimer(
			StartGameTransitionTimer,
			FTimerDelegate::CreateWeakLambda(this, [this]()
			{
				if (CachedGameInstance.IsValid())
				{
					CachedGameInstance->StartNewGame();
				}
			}),
			0.75f,
			false);
	}
	else
	{
		CachedGameInstance->StartNewGame();
	}
}

void UMainMenuWidget::HandleContinueClicked()
{
	if (!CachedGameInstance.IsValid() || !CachedGameInstance->HasSaveGame())
	{
		return;
	}

	TransitionMenuCamera(EMainMenuCameraTarget::StartingGame, 0.65f);

	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().SetTimer(
			StartGameTransitionTimer,
			FTimerDelegate::CreateWeakLambda(this, [this]()
			{
				if (CachedGameInstance.IsValid())
				{
					CachedGameInstance->ContinueGame();
				}
			}),
			0.65f,
			false);
	}
	else
	{
		CachedGameInstance->ContinueGame();
	}
}

void UMainMenuWidget::HandleChapterSelectorClicked()
{
	if (WidgetSwitcher_SubMenus && ChapterSelectorPanel)
	{
		ChapterSelectorPanel->PopulateChapters();
		WidgetSwitcher_SubMenus->SetActiveWidget(ChapterSelectorPanel);
	}

	TransitionMenuCamera(EMainMenuCameraTarget::ChapterSelect, DefaultCameraBlendTime);
}

void UMainMenuWidget::HandleOptionsClicked()
{
	if (WidgetSwitcher_SubMenus && OptionsPanel)
	{
		WidgetSwitcher_SubMenus->SetActiveWidget(OptionsPanel);
	}

	TransitionMenuCamera(EMainMenuCameraTarget::Options, DefaultCameraBlendTime);
}

void UMainMenuWidget::HandleQuitClicked()
{
	UKismetSystemLibrary::QuitGame(this, GetOwningPlayer(), EQuitPreference::Quit, false);
}

void UMainMenuWidget::HandleInputDeviceChanged(EInputDeviceType NewDevice)
{
	UpdateInputHintBar(NewDevice);

	if (APlayerController* PC = GetOwningPlayer())
	{
		PC->bShowMouseCursor = (NewDevice == EInputDeviceType::KeyboardMouse);
	}
}

void UMainMenuWidget::UpdateInputHintBar(EInputDeviceType DeviceType)
{
	if (!Txt_InputHintBar)
	{
		return;
	}

	switch (DeviceType)
	{
	case EInputDeviceType::KeyboardMouse:
		Txt_InputHintBar->SetText(NSLOCTEXT("StarWarsUI", "MenuHintsKBM", "[Clic Izq / Enter] Seleccionar   |   [ESC] Volver"));
		break;
	case EInputDeviceType::GamepadDualSense:
		Txt_InputHintBar->SetText(NSLOCTEXT("StarWarsUI", "MenuHintsPS", "[✕] Seleccionar   |   [○] Volver   |   [L] Navegar"));
		break;
	default:
		Txt_InputHintBar->SetText(NSLOCTEXT("StarWarsUI", "MenuHintsXbox", "[A] Seleccionar   |   [B] Volver   |   [LS] Navegar"));
		break;
	}
}

FName UMainMenuWidget::GetCameraTagForPreset(EMainMenuCameraTarget Preset) const
{
	switch (Preset)
	{
	case EMainMenuCameraTarget::ChapterSelect:
		return Tag_ChapterSelectCamera;
	case EMainMenuCameraTarget::Options:
		return Tag_OptionsCamera;
	case EMainMenuCameraTarget::StartingGame:
		return Tag_StartGameCamera;
	case EMainMenuCameraTarget::Overview:
	default:
		return Tag_OverviewCamera;
	}
}
