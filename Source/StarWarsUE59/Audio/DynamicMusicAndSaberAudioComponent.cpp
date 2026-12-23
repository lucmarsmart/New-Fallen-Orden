#include "Audio/DynamicMusicAndSaberAudioComponent.h"

#include "Components/AudioComponent.h"
#include "Components/SceneComponent.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "Kismet/GameplayStatics.h"
#include "Quartz/AudioMixerClockHandle.h"
#include "Quartz/QuartzSubsystem.h"
#include "Sound/SoundBase.h"
#include "VFX/LightsaberVFXComponent.h"

namespace StarWarsAudioParams
{
	// Lightsaber MetaSound inputs
	static const FName BladeVelocity(TEXT("BladeVelocity"));
	static const FName SwingPitch(TEXT("SwingPitch"));
	static const FName HumIntensity(TEXT("HumIntensity"));
	static const FName IsIgnited(TEXT("IsIgnited"));
	static const FName ImpactForce(TEXT("ImpactForce"));
	static const FName WallScrapeIntensity(TEXT("WallScrapeIntensity"));
	static const FName OnIgnite(TEXT("OnIgnite"));
	static const FName OnRetract(TEXT("OnRetract"));
	static const FName OnImpact(TEXT("OnImpact"));
	static const FName OnClash(TEXT("OnClash"));

	// Dynamic Music MetaSound stem inputs
	static const FName StemExploration(TEXT("Stem_Exploration"));
	static const FName StemStealth(TEXT("Stem_Stealth"));
	static const FName StemCombat(TEXT("Stem_Combat"));
	static const FName StemBoss(TEXT("Stem_Boss"));
	static const FName StemCinematic(TEXT("Stem_Cinematic"));
	static const FName BossPhaseIntensity(TEXT("BossPhaseIntensity"));
}

UDynamicMusicAndSaberAudioComponent::UDynamicMusicAndSaberAudioComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.TickGroup = TG_PostUpdateWork;

	// Populate default AAA music state stem weights
	FMusicStateStemWeights ExplorationCfg;
	ExplorationCfg.ExplorationWeight = 1.0f;
	ExplorationCfg.TargetBPM = 88.0f;
	ExplorationCfg.CrossfadeSpeed = 1.6f;
	MusicStateConfigs.Add(EMusicGameplayState::Exploration, ExplorationCfg);

	FMusicStateStemWeights StealthCfg;
	StealthCfg.ExplorationWeight = 0.15f;
	StealthCfg.StealthWeight = 1.0f;
	StealthCfg.TargetBPM = 76.0f;
	StealthCfg.CrossfadeSpeed = 2.0f;
	MusicStateConfigs.Add(EMusicGameplayState::Stealth, StealthCfg);

	FMusicStateStemWeights CombatCfg;
	CombatCfg.CombatWeight = 1.0f;
	CombatCfg.TargetBPM = 124.0f;
	CombatCfg.CrossfadeSpeed = 3.5f;
	MusicStateConfigs.Add(EMusicGameplayState::Combat, CombatCfg);

	FMusicStateStemWeights BossCfg;
	BossCfg.CombatWeight = 0.65f;
	BossCfg.BossWeight = 1.0f;
	BossCfg.TargetBPM = 138.0f;
	BossCfg.CrossfadeSpeed = 4.0f;
	MusicStateConfigs.Add(EMusicGameplayState::BossFight, BossCfg);

	FMusicStateStemWeights CinematicCfg;
	CinematicCfg.CinematicWeight = 1.0f;
	CinematicCfg.TargetBPM = 84.0f;
	CinematicCfg.CrossfadeSpeed = 2.5f;
	MusicStateConfigs.Add(EMusicGameplayState::Cinematic, CinematicCfg);

	CurrentStemMix = ExplorationCfg;
	TargetStemMix = ExplorationCfg;
}

void UDynamicMusicAndSaberAudioComponent::BeginPlay()
{
	Super::BeginPlay();

	if (AActor* OwnerActor = GetOwner())
	{
		LinkedVFXComponent = OwnerActor->FindComponentByClass<ULightsaberVFXComponent>();
		if (LinkedVFXComponent.IsValid())
		{
			LinkedVFXComponent->OnBladeStateChanged.AddDynamic(this, &UDynamicMusicAndSaberAudioComponent::HandleLinkedVFXBladeStateChanged);
		}
		if (!SaberMeshComponent.IsValid())
		{
			SaberMeshComponent = OwnerActor->GetRootComponent();
		}
	}

	InitializeAudioComponents();
	InitializeQuartzClock();
}

void UDynamicMusicAndSaberAudioComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (LinkedVFXComponent.IsValid())
	{
		LinkedVFXComponent->OnBladeStateChanged.RemoveDynamic(this, &UDynamicMusicAndSaberAudioComponent::HandleLinkedVFXBladeStateChanged);
	}

	if (QuartzClockHandle)
	{
		UQuartzClockHandle* RawClockHandle = QuartzClockHandle.Get();
		RawClockHandle->StopClock(this, false, RawClockHandle);
		QuartzClockHandle = nullptr;
	}

	Super::EndPlay(EndPlayReason);
}

void UDynamicMusicAndSaberAudioComponent::InitializeAudioComponents()
{
	AActor* OwnerActor = GetOwner();
	if (!OwnerActor)
	{
		return;
	}

	USceneComponent* AttachTarget = SaberMeshComponent.IsValid() ? SaberMeshComponent.Get() : OwnerActor->GetRootComponent();

	if (!SaberAudioComponent)
	{
		SaberAudioComponent = NewObject<UAudioComponent>(OwnerActor, TEXT("SaberMetaSoundAudioComp"));
		if (SaberAudioComponent)
		{
			SaberAudioComponent->bAutoActivate = false;
			SaberAudioComponent->bAllowSpatialization = true;
			SaberAudioComponent->bOverrideAttenuation = false;
			SaberAudioComponent->RegisterComponent();

			if (AttachTarget)
			{
				SaberAudioComponent->AttachToComponent(
					AttachTarget,
					FAttachmentTransformRules::SnapToTargetNotIncludingScale,
					BladeBaseSocketName);
			}

			if (SaberMetaSoundAsset)
			{
				SaberAudioComponent->SetSound(SaberMetaSoundAsset);
				SaberAudioComponent->Play();
			}
		}
	}

	if (!MusicAudioComponent)
	{
		MusicAudioComponent = NewObject<UAudioComponent>(OwnerActor, TEXT("DynamicMusicQuartzAudioComp"));
		if (MusicAudioComponent)
		{
			MusicAudioComponent->bAutoActivate = false;
			MusicAudioComponent->bIsUISound = true;
			MusicAudioComponent->bAllowSpatialization = false;
			MusicAudioComponent->RegisterComponent();

			if (DynamicMusicMetaSoundAsset)
			{
				MusicAudioComponent->SetSound(DynamicMusicMetaSoundAsset);
			}
		}
	}
}

void UDynamicMusicAndSaberAudioComponent::InitializeQuartzClock()
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	UQuartzSubsystem* QuartzSubsystem = UQuartzSubsystem::Get(World);
	if (!QuartzSubsystem)
	{
		return;
	}

	FQuartzClockSettings ClockSettings;
	ClockSettings.TimeSignature.NumBeats = FMath::Max(1, BeatsPerBar);
	ClockSettings.TimeSignature.BeatType = EQuartzTimeSignatureQuantization::QuarterNote;
	ClockSettings.bIgnoreLevelChange = false;

	QuartzClockHandle = QuartzSubsystem->CreateNewClock(this, QuartzClockName, ClockSettings, true, true);
	if (!QuartzClockHandle)
	{
		return;
	}

	FOnQuartzCommandEventBP EmptyCommandDelegate;
	FQuartzQuantizationBoundary QuantizationBoundary(
		EQuartzCommandQuantization::Bar,
		1.0f,
		EQuarztQuantizationReference::BarRelative,
		true);

	UQuartzClockHandle* RawClockHandle = QuartzClockHandle.Get();
	RawClockHandle->SetBeatsPerMinute(this, QuantizationBoundary, EmptyCommandDelegate, RawClockHandle, DefaultBPM);

	FOnQuartzMetronomeEventBP MetronomeDelegate;
	MetronomeDelegate.BindUFunction(this, FName(TEXT("HandleQuartzMetronomeTick")));
	RawClockHandle->SubscribeToQuantizationEvent(this, EQuartzCommandQuantization::Beat, MetronomeDelegate, RawClockHandle);

	RawClockHandle->StartClock(this, RawClockHandle);
	QuartzClockHandle = RawClockHandle;

	if (MusicAudioComponent && DynamicMusicMetaSoundAsset)
	{
		MusicAudioComponent->PlayQuantized(
			this,
			RawClockHandle,
			QuantizationBoundary,
			EmptyCommandDelegate,
			0.0f,
			0.0f,
			1.0f,
			EAudioFaderCurve::Linear);
		QuartzClockHandle = RawClockHandle;
	}
}

void UDynamicMusicAndSaberAudioComponent::BindSaberSource(USceneComponent* InSaberMesh, FName InBaseSocket, FName InTipSocket)
{
	SaberMeshComponent = InSaberMesh;
	BladeBaseSocketName = InBaseSocket;
	BladeTipSocketName = InTipSocket;
	bHasPreviousFramePose = false;

	if (SaberAudioComponent && SaberMeshComponent.IsValid())
	{
		SaberAudioComponent->AttachToComponent(
			SaberMeshComponent.Get(),
			FAttachmentTransformRules::SnapToTargetNotIncludingScale,
			BladeBaseSocketName);
	}
}

void UDynamicMusicAndSaberAudioComponent::SetSaberIgnited(bool bInIgnited)
{
	if (bIsIgnited == bInIgnited)
	{
		return;
	}

	bIsIgnited = bInIgnited;

	if (SaberAudioComponent)
	{
		if (SaberMetaSoundAsset && !SaberAudioComponent->IsPlaying())
		{
			SaberAudioComponent->Play();
		}

		SaberAudioComponent->SetBoolParameter(StarWarsAudioParams::IsIgnited, bIsIgnited);
		SaberAudioComponent->SetTriggerParameter(bIsIgnited ? StarWarsAudioParams::OnIgnite : StarWarsAudioParams::OnRetract);
	}
}

void UDynamicMusicAndSaberAudioComponent::TriggerSaberImpact(float NormalizedForce, bool bIsSaberClash)
{
	CurrentImpactForce = FMath::Clamp(FMath::Max(CurrentImpactForce, NormalizedForce), 0.0f, 1.0f);

	if (SaberAudioComponent)
	{
		SaberAudioComponent->SetFloatParameter(StarWarsAudioParams::ImpactForce, CurrentImpactForce);
		SaberAudioComponent->SetTriggerParameter(bIsSaberClash ? StarWarsAudioParams::OnClash : StarWarsAudioParams::OnImpact);
	}
}

void UDynamicMusicAndSaberAudioComponent::SetWallScrapeState(bool bScraping, float ScrapeIntensity)
{
	bIsWallScraping = bScraping;
	WallScrapeIntensity = bScraping ? FMath::Clamp(ScrapeIntensity, 0.0f, 1.0f) : 0.0f;

	if (SaberAudioComponent)
	{
		SaberAudioComponent->SetFloatParameter(StarWarsAudioParams::WallScrapeIntensity, WallScrapeIntensity);
	}
}

void UDynamicMusicAndSaberAudioComponent::SetMusicState(EMusicGameplayState NewState, bool bImmediate)
{
	if (NewState == CurrentMusicState && !bHasPendingMusicTransition)
	{
		return;
	}

	PendingMusicState = NewState;

	if (bImmediate || !QuartzClockHandle)
	{
		ApplyPendingMusicTransition();
	}
	else
	{
		bHasPendingMusicTransition = true;
	}
}

void UDynamicMusicAndSaberAudioComponent::ApplyPendingMusicTransition()
{
	const EMusicGameplayState OldState = CurrentMusicState;
	CurrentMusicState = PendingMusicState;
	bHasPendingMusicTransition = false;

	if (const FMusicStateStemWeights* FoundConfig = MusicStateConfigs.Find(CurrentMusicState))
	{
		TargetStemMix = *FoundConfig;

		if (QuartzClockHandle)
		{
			FOnQuartzCommandEventBP EmptyDelegate;
			FQuartzQuantizationBoundary Boundary(StateTransitionQuantization, 1.0f, EQuarztQuantizationReference::BarRelative, true);
			UQuartzClockHandle* RawClockHandle = QuartzClockHandle.Get();
			RawClockHandle->SetBeatsPerMinute(this, Boundary, EmptyDelegate, RawClockHandle, FoundConfig->TargetBPM);
			QuartzClockHandle = RawClockHandle;
		}
	}

	if (OldState != CurrentMusicState)
	{
		OnMusicStateChanged.Broadcast(OldState, CurrentMusicState);
	}
}

void UDynamicMusicAndSaberAudioComponent::PlayQuantizedStinger(USoundBase* StingerSound, EQuartzCommandQuantization Quantization)
{
	if (!StingerSound)
	{
		return;
	}

	AActor* OwnerActor = GetOwner();
	if (!OwnerActor)
	{
		return;
	}

	if (!QuartzClockHandle)
	{
		UGameplayStatics::PlaySound2D(this, StingerSound);
		return;
	}

	UAudioComponent* StingerComp = NewObject<UAudioComponent>(OwnerActor);
	if (!StingerComp)
	{
		return;
	}

	StingerComp->bAutoDestroy = true;
	StingerComp->bIsUISound = true;
	StingerComp->bAllowSpatialization = false;
	StingerComp->SetSound(StingerSound);
	StingerComp->RegisterComponent();

	FOnQuartzCommandEventBP EmptyDelegate;
	FQuartzQuantizationBoundary Boundary(Quantization, 1.0f, EQuarztQuantizationReference::BarRelative, true);
	UQuartzClockHandle* RawClockHandle = QuartzClockHandle.Get();
	StingerComp->PlayQuantized(this, RawClockHandle, Boundary, EmptyDelegate);
	QuartzClockHandle = RawClockHandle;
}

void UDynamicMusicAndSaberAudioComponent::SetBossPhaseIntensity(int32 PhaseIndex)
{
	// Phase 1 = 0.33, Phase 2 = 0.66, Phase 3+ = 1.0
	BossPhaseIntensity = FMath::Clamp(static_cast<float>(PhaseIndex) / 3.0f, 0.0f, 1.0f);
	if (MusicAudioComponent)
	{
		MusicAudioComponent->SetFloatParameter(StarWarsAudioParams::BossPhaseIntensity, BossPhaseIntensity);
	}
}

void UDynamicMusicAndSaberAudioComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	UpdateSaberMetaSoundParameters(DeltaTime);
	UpdateMusicStemMix(DeltaTime);
}

void UDynamicMusicAndSaberAudioComponent::UpdateSaberMetaSoundParameters(float DeltaTime)
{
	const FVector BaseLoc = ResolveBladeBaseLocation();
	const FVector TipLoc = ResolveBladeTipLocation();
	const FVector BladeDir = (TipLoc - BaseLoc).GetSafeNormal();

	float InstantLinearVelocity = 0.0f;
	float InstantAngularVelocityDeg = 0.0f;

	if (bHasPreviousFramePose && DeltaTime > KINDA_SMALL_NUMBER)
	{
		InstantLinearVelocity = FVector::Dist(TipLoc, PreviousTipLocation) / DeltaTime;

		const float DotClamped = FMath::Clamp(FVector::DotProduct(PreviousBladeDirection, BladeDir), -1.0f, 1.0f);
		const float DeltaAngleDeg = FMath::RadiansToDegrees(FMath::Acos(DotClamped));
		InstantAngularVelocityDeg = DeltaAngleDeg / DeltaTime;
	}

	PreviousTipLocation = TipLoc;
	PreviousBladeDirection = BladeDir.IsNearlyZero() ? FVector::UpVector : BladeDir;
	bHasPreviousFramePose = true;

	// Combine linear tip speed and angular swing speed for responsive Ben Burtt-style Doppler modulation
	const float LinearAlpha = FMath::Clamp(InstantLinearVelocity / FMath::Max(MaxSwingVelocityCmPerSec, 1.0f), 0.0f, 1.0f);
	const float AngularAlpha = FMath::Clamp(InstantAngularVelocityDeg / FMath::Max(MaxAngularVelocityDegPerSec, 1.0f), 0.0f, 1.0f);
	const float CombinedSwingEnergy = FMath::Clamp(FMath::Max(LinearAlpha, AngularAlpha * 0.9f), 0.0f, 1.0f);

	SmoothedBladeVelocity = FMath::FInterpTo(SmoothedBladeVelocity, InstantLinearVelocity, DeltaTime, VelocityInterpSpeed);

	const float TargetPitch = FMath::Lerp(MinSwingPitchMultiplier, MaxSwingPitchMultiplier, CombinedSwingEnergy);
	CurrentSwingPitch = FMath::FInterpTo(CurrentSwingPitch, TargetPitch, DeltaTime, VelocityInterpSpeed);

	float TargetHum = bIsIgnited ? (0.65f + 0.35f * CombinedSwingEnergy) : 0.0f;
	if (LinkedVFXComponent.IsValid())
	{
		TargetHum *= LinkedVFXComponent->GetBladeExtensionAlpha();
	}
	CurrentHumIntensity = FMath::FInterpTo(CurrentHumIntensity, TargetHum, DeltaTime, 12.0f);

	if (CurrentImpactForce > 0.0f)
	{
		CurrentImpactForce = FMath::Max(0.0f, CurrentImpactForce - ImpactForceDecayRate * DeltaTime);
	}

	if (SaberAudioComponent)
	{
		SaberAudioComponent->SetFloatParameter(StarWarsAudioParams::BladeVelocity, SmoothedBladeVelocity);
		SaberAudioComponent->SetFloatParameter(StarWarsAudioParams::SwingPitch, CurrentSwingPitch);
		SaberAudioComponent->SetFloatParameter(StarWarsAudioParams::HumIntensity, CurrentHumIntensity);
		SaberAudioComponent->SetBoolParameter(StarWarsAudioParams::IsIgnited, bIsIgnited);
		SaberAudioComponent->SetFloatParameter(StarWarsAudioParams::ImpactForce, CurrentImpactForce);
		if (!bIsWallScraping && WallScrapeIntensity > 0.0f)
		{
			WallScrapeIntensity = FMath::FInterpTo(WallScrapeIntensity, 0.0f, DeltaTime, 10.0f);
			SaberAudioComponent->SetFloatParameter(StarWarsAudioParams::WallScrapeIntensity, WallScrapeIntensity);
		}
	}
}

void UDynamicMusicAndSaberAudioComponent::UpdateMusicStemMix(float DeltaTime)
{
	const float Speed = FMath::Max(0.5f, TargetStemMix.CrossfadeSpeed);

	CurrentStemMix.ExplorationWeight = FMath::FInterpTo(CurrentStemMix.ExplorationWeight, TargetStemMix.ExplorationWeight, DeltaTime, Speed);
	CurrentStemMix.StealthWeight     = FMath::FInterpTo(CurrentStemMix.StealthWeight,     TargetStemMix.StealthWeight,     DeltaTime, Speed);
	CurrentStemMix.CombatWeight      = FMath::FInterpTo(CurrentStemMix.CombatWeight,      TargetStemMix.CombatWeight,      DeltaTime, Speed);
	CurrentStemMix.BossWeight        = FMath::FInterpTo(CurrentStemMix.BossWeight,        TargetStemMix.BossWeight,        DeltaTime, Speed);
	CurrentStemMix.CinematicWeight   = FMath::FInterpTo(CurrentStemMix.CinematicWeight,   TargetStemMix.CinematicWeight,   DeltaTime, Speed);

	if (MusicAudioComponent)
	{
		MusicAudioComponent->SetFloatParameter(StarWarsAudioParams::StemExploration, CurrentStemMix.ExplorationWeight);
		MusicAudioComponent->SetFloatParameter(StarWarsAudioParams::StemStealth,     CurrentStemMix.StealthWeight);
		MusicAudioComponent->SetFloatParameter(StarWarsAudioParams::StemCombat,      CurrentStemMix.CombatWeight);
		MusicAudioComponent->SetFloatParameter(StarWarsAudioParams::StemBoss,        CurrentStemMix.BossWeight);
		MusicAudioComponent->SetFloatParameter(StarWarsAudioParams::StemCinematic,   CurrentStemMix.CinematicWeight);
	}
}

void UDynamicMusicAndSaberAudioComponent::HandleQuartzMetronomeTick(
	FName ClockName,
	EQuartzCommandQuantization QuantizationType,
	int32 NumBars,
	int32 Beat,
	float BeatFraction)
{
	OnMusicQuartzBeat.Broadcast(NumBars, Beat);

	if (bHasPendingMusicTransition)
	{
		const bool bIsBarBoundary = (Beat == 1);
		const bool bQuantizeOnBeat = (StateTransitionQuantization == EQuartzCommandQuantization::Beat);
		if (bIsBarBoundary || bQuantizeOnBeat)
		{
			ApplyPendingMusicTransition();
		}
	}
}

void UDynamicMusicAndSaberAudioComponent::HandleLinkedVFXBladeStateChanged(bool bNewIgnited)
{
	SetSaberIgnited(bNewIgnited);
}

FVector UDynamicMusicAndSaberAudioComponent::ResolveBladeBaseLocation() const
{
	if (LinkedVFXComponent.IsValid())
	{
		return LinkedVFXComponent->GetBladeBaseWorldLocation();
	}
	if (SaberMeshComponent.IsValid())
	{
		return SaberMeshComponent->DoesSocketExist(BladeBaseSocketName)
			? SaberMeshComponent->GetSocketLocation(BladeBaseSocketName)
			: SaberMeshComponent->GetComponentLocation();
	}
	return GetOwner() ? GetOwner()->GetActorLocation() : FVector::ZeroVector;
}

FVector UDynamicMusicAndSaberAudioComponent::ResolveBladeTipLocation() const
{
	if (LinkedVFXComponent.IsValid())
	{
		return LinkedVFXComponent->GetBladeTipWorldLocation();
	}
	if (SaberMeshComponent.IsValid())
	{
		if (SaberMeshComponent->DoesSocketExist(BladeTipSocketName))
		{
			return SaberMeshComponent->GetSocketLocation(BladeTipSocketName);
		}
		return ResolveBladeBaseLocation() + SaberMeshComponent->GetUpVector() * 110.0f;
	}
	return ResolveBladeBaseLocation() + FVector(0.0f, 0.0f, 110.0f);
}
