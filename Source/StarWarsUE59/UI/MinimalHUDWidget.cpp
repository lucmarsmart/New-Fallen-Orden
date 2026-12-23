#include "UI/MinimalHUDWidget.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "Components/PanelWidget.h"

void UMinimalHUDWidget::NativeConstruct()
{
	Super::NativeConstruct();

	// Initialize clean default bars
	UpdatePlayerHealth(100.0f, 100.0f);
	UpdatePlayerForce(100.0f, 100.0f);
	UpdatePlayerPosture(100.0f, 100.0f, false);
	UpdateSaberStance(ESaberStanceUI::Single, ESaberStanceUI::DoubleBladed);
	UpdateStimCharges(4, 4);

	HideBossBar();
	PulseHUDVisibility(3.0f);
}

void UMinimalHUDWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	// Smoothly catch up the delayed damage-trail ghost bar for Player Health
	if (Bar_PlayerHealthTrail && !FMath::IsNearlyEqual(DisplayedPlayerHealthTrailPct, TargetPlayerHealthPct, 0.001f))
	{
		if (DisplayedPlayerHealthTrailPct > TargetPlayerHealthPct)
		{
			DisplayedPlayerHealthTrailPct = FMath::FInterpTo(DisplayedPlayerHealthTrailPct, TargetPlayerHealthPct, InDeltaTime, HealthTrailInterpSpeed);
		}
		else
		{
			DisplayedPlayerHealthTrailPct = TargetPlayerHealthPct;
		}
		Bar_PlayerHealthTrail->SetPercent(DisplayedPlayerHealthTrailPct);
	}

	// Smoothly catch up the delayed damage-trail ghost bar for Boss Health
	if (bIsBossActive && Bar_BossHealthTrail && !FMath::IsNearlyEqual(DisplayedBossHealthTrailPct, TargetBossHealthPct, 0.001f))
	{
		if (DisplayedBossHealthTrailPct > TargetBossHealthPct)
		{
			DisplayedBossHealthTrailPct = FMath::FInterpTo(DisplayedBossHealthTrailPct, TargetBossHealthPct, InDeltaTime, HealthTrailInterpSpeed);
		}
		else
		{
			DisplayedBossHealthTrailPct = TargetBossHealthPct;
		}
		Bar_BossHealthTrail->SetPercent(DisplayedBossHealthTrailPct);
	}

	// Minimalist out-of-combat opacity management
	if (VisibilityHoldTimer > 0.0f)
	{
		VisibilityHoldTimer = FMath::Max(0.0f, VisibilityHoldTimer - InDeltaTime);
	}

	const bool bShouldBeFullOpacity = bIsInCombat || bIsBossActive || (VisibilityHoldTimer > 0.0f) || (TargetPlayerHealthPct < 0.99f);
	const float DesiredOpacity = bShouldBeFullOpacity ? 1.0f : OutOfCombatOpacity;

	if (Panel_PlayerCluster && !FMath::IsNearlyEqual(CurrentClusterOpacity, DesiredOpacity, 0.005f))
	{
		CurrentClusterOpacity = FMath::FInterpTo(CurrentClusterOpacity, DesiredOpacity, InDeltaTime, HUDFadeInterpSpeed);
		Panel_PlayerCluster->SetRenderOpacity(CurrentClusterOpacity);
	}
}

void UMinimalHUDWidget::UpdatePlayerHealth(float CurrentHealth, float MaxHealth)
{
	const float SafeMax = FMath::Max(MaxHealth, 1.0f);
	const float NewPct = FMath::Clamp(CurrentHealth / SafeMax, 0.0f, 1.0f);

	if (NewPct < TargetPlayerHealthPct)
	{
		PulseHUDVisibility(5.0f);
	}
	else if (NewPct > TargetPlayerHealthPct)
	{
		DisplayedPlayerHealthTrailPct = NewPct;
		PulseHUDVisibility(3.5f);
	}

	TargetPlayerHealthPct = NewPct;

	if (Bar_PlayerHealth)
	{
		Bar_PlayerHealth->SetPercent(TargetPlayerHealthPct);
	}
	if (Bar_PlayerHealthTrail && DisplayedPlayerHealthTrailPct < TargetPlayerHealthPct)
	{
		DisplayedPlayerHealthTrailPct = TargetPlayerHealthPct;
		Bar_PlayerHealthTrail->SetPercent(DisplayedPlayerHealthTrailPct);
	}

	OnPlayerHealthChanged.Broadcast(CurrentHealth, SafeMax);
}

void UMinimalHUDWidget::UpdatePlayerForce(float CurrentForce, float MaxForce)
{
	const float SafeMax = FMath::Max(MaxForce, 1.0f);
	const float Pct = FMath::Clamp(CurrentForce / SafeMax, 0.0f, 1.0f);

	if (Bar_PlayerForce)
	{
		Bar_PlayerForce->SetPercent(Pct);
	}

	if (Pct < 0.99f)
	{
		PulseHUDVisibility(4.0f);
	}

	OnPlayerForceChanged.Broadcast(CurrentForce, SafeMax);
}

void UMinimalHUDWidget::UpdatePlayerPosture(float CurrentPosture, float MaxPosture, bool bIsGuardBroken)
{
	const float SafeMax = FMath::Max(MaxPosture, 1.0f);
	const float Pct = FMath::Clamp(CurrentPosture / SafeMax, 0.0f, 1.0f);

	if (Bar_PlayerPosture)
	{
		Bar_PlayerPosture->SetPercent(Pct);
		Bar_PlayerPosture->SetFillColorAndOpacity(bIsGuardBroken ? GuardBrokenColor : NormalPostureColor);
	}

	if (Pct < 0.99f || bIsGuardBroken)
	{
		PulseHUDVisibility(4.5f);
	}

	OnPlayerPostureChanged.Broadcast(CurrentPosture, SafeMax);
}

void UMinimalHUDWidget::UpdateSaberStance(ESaberStanceUI ActiveStance, ESaberStanceUI SecondaryStance)
{
	if (Txt_ActiveStance)
	{
		Txt_ActiveStance->SetText(GetStanceDisplayName(ActiveStance));
	}
	if (Txt_SecondaryStance)
	{
		Txt_SecondaryStance->SetText(GetStanceDisplayName(SecondaryStance));
	}

	PulseHUDVisibility(3.5f);
	OnSaberStanceChanged.Broadcast(ActiveStance);
}

void UMinimalHUDWidget::UpdateStimCharges(int32 CurrentCharges, int32 MaxCharges)
{
	if (Txt_StimCount)
	{
		Txt_StimCount->SetText(FText::FromString(FString::Printf(TEXT("%d / %d"), FMath::Max(0, CurrentCharges), FMath::Max(1, MaxCharges))));
	}
	PulseHUDVisibility(3.0f);
}

void UMinimalHUDWidget::ShowBossBar(const FText& BossName, const FText& BossSubtitle, float MaxHealth, float MaxPosture)
{
	bIsBossActive = true;
	TargetBossHealthPct = 1.0f;
	DisplayedBossHealthTrailPct = 1.0f;

	if (Panel_BossCluster)
	{
		Panel_BossCluster->SetVisibility(ESlateVisibility::HitTestInvisible);
	}
	if (Txt_BossName)
	{
		Txt_BossName->SetText(BossName);
	}
	if (Txt_BossSubtitle)
	{
		Txt_BossSubtitle->SetText(BossSubtitle);
	}
	if (Txt_BossPhaseBadge)
	{
		Txt_BossPhaseBadge->SetText(NSLOCTEXT("StarWarsUI", "BossPhase1", "FASE I"));
	}

	UpdateBossHealth(MaxHealth, MaxHealth);
	UpdateBossPosture(MaxPosture, MaxPosture);
}

void UMinimalHUDWidget::UpdateBossHealth(float CurrentHealth, float MaxHealth)
{
	const float SafeMax = FMath::Max(MaxHealth, 1.0f);
	TargetBossHealthPct = FMath::Clamp(CurrentHealth / SafeMax, 0.0f, 1.0f);

	if (Bar_BossHealth)
	{
		Bar_BossHealth->SetPercent(TargetBossHealthPct);
	}
}

void UMinimalHUDWidget::UpdateBossPosture(float CurrentPosture, float MaxPosture)
{
	const float SafeMax = FMath::Max(MaxPosture, 1.0f);
	const float Pct = FMath::Clamp(CurrentPosture / SafeMax, 0.0f, 1.0f);

	if (Bar_BossPosture)
	{
		Bar_BossPosture->SetPercent(Pct);
	}
}

void UMinimalHUDWidget::UpdateBossPhase(int32 NewPhaseIndex)
{
	if (!Txt_BossPhaseBadge)
	{
		return;
	}

	switch (NewPhaseIndex)
	{
	case 2:
		Txt_BossPhaseBadge->SetText(NSLOCTEXT("StarWarsUI", "BossPhase2", "FASE II"));
		break;
	case 3:
		Txt_BossPhaseBadge->SetText(NSLOCTEXT("StarWarsUI", "BossPhase3", "FASE III"));
		break;
	default:
		Txt_BossPhaseBadge->SetText(NSLOCTEXT("StarWarsUI", "BossPhase1", "FASE I"));
		break;
	}
}

void UMinimalHUDWidget::HideBossBar()
{
	bIsBossActive = false;

	if (Panel_BossCluster)
	{
		Panel_BossCluster->SetVisibility(ESlateVisibility::Collapsed);
	}
}

void UMinimalHUDWidget::SetCombatState(bool bInCombat)
{
	bIsInCombat = bInCombat;
	if (bInCombat)
	{
		VisibilityHoldTimer = 5.0f;
	}
}

void UMinimalHUDWidget::PulseHUDVisibility(float HoldDuration)
{
	VisibilityHoldTimer = FMath::Max(VisibilityHoldTimer, HoldDuration);
}

FText UMinimalHUDWidget::GetStanceDisplayName(ESaberStanceUI Stance)
{
	switch (Stance)
	{
	case ESaberStanceUI::DoubleBladed:
		return NSLOCTEXT("StarWarsUI", "StanceDouble", "DOBLE HOJA");
	case ESaberStanceUI::DualWield:
		return NSLOCTEXT("StarWarsUI", "StanceDual", "DOBLE SABLE");
	case ESaberStanceUI::Crossguard:
		return NSLOCTEXT("StarWarsUI", "StanceCrossguard", "GUARDA CRUZADA");
	case ESaberStanceUI::Single:
	default:
		return NSLOCTEXT("StarWarsUI", "StanceSingle", "HOJA SIMPLE");
	}
}
