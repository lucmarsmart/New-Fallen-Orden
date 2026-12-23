#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UI/StarWarsGameInstance.h"
#include "MainMenuWidget.generated.h"

class UButton;
class UTextBlock;
class UWidgetSwitcher;
class UWidgetAnimation;
class UChapterSelectorWidget;

/** Camera anchor presets in the live-rendered UE 5.9 Main Menu level */
UENUM(BlueprintType)
enum class EMainMenuCameraTarget : uint8
{
	Overview		UMETA(DisplayName = "Protagonista Meditando / Nave"),
	ChapterSelect	UMETA(DisplayName = "Mesa Holográfica Galáctica"),
	Options			UMETA(DisplayName = "Consola de Sistemas"),
	StartingGame	UMETA(DisplayName = "Transición al Sable / Nave")
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnMenuCameraTransitionRequested, EMainMenuCameraTarget, NewCameraTarget);

/**
 * AAA Real-Time Main Menu Widget (UMG / CommonUI-ready):
 * - Sits over a live CineCameraActor scene (MetaHuman meditating beside their starship)
 * - Binds: Nueva Partida, Continuar, Selector de Capítulos (1..10), Opciones, Salir
 * - Smoothly blends CineCamera view targets when switching sub-menus
 * - Dynamically swaps footer button glyphs between Keyboard+Mouse and Gamepad
 */
UCLASS(Abstract, Blueprintable)
class STARWARSUE59_API UMainMenuWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

	/** Transitions live background CineCamera smoothly to the requested menu preset */
	UFUNCTION(BlueprintCallable, Category = "StarWars|MainMenu")
	void TransitionMenuCamera(EMainMenuCameraTarget TargetPreset, float BlendTime = 1.15f);

	/** Returns from Chapter Selector or Options back to the root Main Menu buttons */
	UFUNCTION(BlueprintCallable, Category = "StarWars|MainMenu")
	void ReturnToRootMenu();

	/** Refreshes Continue button state and dynamic input prompts */
	UFUNCTION(BlueprintCallable, Category = "StarWars|MainMenu")
	void RefreshMenuState();

public:
	UPROPERTY(BlueprintAssignable, Category = "StarWars|MainMenu")
	FOnMenuCameraTransitionRequested OnCameraTransitionRequested;

protected:
	UFUNCTION()
	void HandleNewGameClicked();

	UFUNCTION()
	void HandleContinueClicked();

	UFUNCTION()
	void HandleChapterSelectorClicked();

	UFUNCTION()
	void HandleOptionsClicked();

	UFUNCTION()
	void HandleQuitClicked();

	UFUNCTION()
	void HandleInputDeviceChanged(EInputDeviceType NewDevice);

	void UpdateInputHintBar(EInputDeviceType DeviceType);
	FName GetCameraTagForPreset(EMainMenuCameraTarget Preset) const;

protected:
	// Core mandatory Main Menu buttons
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> Btn_NewGame;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> Btn_Continue;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> Btn_ChapterSelector;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> Btn_Options;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> Btn_Quit;

	// Optional sub-menu switcher & widgets for seamless single-level navigation
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UWidgetSwitcher> WidgetSwitcher_SubMenus;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UWidget> RootMenuPanel;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UChapterSelectorWidget> ChapterSelectorPanel;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UWidget> OptionsPanel;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> Txt_ContinueSubtitle;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> Txt_InputHintBar;

	UPROPERTY(Transient, meta = (BindWidgetAnimOptional))
	TObjectPtr<UWidgetAnimation> Anim_MenuFadeIn;

	/** Camera actor tags placed in L00_MainMenu_Sanctuary for smooth CineCamera blending */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "StarWars|MainMenu|Camera")
	FName Tag_OverviewCamera = FName(TEXT("MenuCam_Overview"));

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "StarWars|MainMenu|Camera")
	FName Tag_ChapterSelectCamera = FName(TEXT("MenuCam_Chapters"));

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "StarWars|MainMenu|Camera")
	FName Tag_OptionsCamera = FName(TEXT("MenuCam_Options"));

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "StarWars|MainMenu|Camera")
	FName Tag_StartGameCamera = FName(TEXT("MenuCam_StartGame"));

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "StarWars|MainMenu|Camera")
	float DefaultCameraBlendTime = 1.15f;

private:
	TWeakObjectPtr<UStarWarsGameInstance> CachedGameInstance;
	FTimerHandle StartGameTransitionTimer;
};
