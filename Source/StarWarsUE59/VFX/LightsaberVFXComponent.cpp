#include "VFX/LightsaberVFXComponent.h"

#include "Components/DecalComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/SceneComponent.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraSystem.h"
#include "PhysicalMaterials/PhysicalMaterial.h"

namespace SaberVFXParams
{
	static const FName BladeExtension(TEXT("User.BladeExtension"));
	static const FName BladeLength(TEXT("User.BladeLength"));
	static const FName KyberColor(TEXT("User.KyberColor"));
	static const FName CoreColor(TEXT("User.CoreColor"));
	static const FName BladeTipVelocity(TEXT("User.BladeTipVelocity"));
	static const FName RibbonWidth(TEXT("User.RibbonWidth"));
	static const FName UnstableIntensity(TEXT("User.UnstableIntensity"));
	static const FName ImpactIntensity(TEXT("User.ImpactIntensity"));
	static const FName DistortionRadius(TEXT("User.DistortionRadius"));
	static const FName DistortionStrength(TEXT("User.DistortionStrength"));
	static const FName WetnessRate(TEXT("User.WetnessRate"));
	static const FName HeatIntensity(TEXT("HeatIntensity"));
}

ULightsaberVFXComponent::ULightsaberVFXComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.TickGroup = TG_PostUpdateWork;
}

void ULightsaberVFXComponent::BeginPlay()
{
	Super::BeginPlay();

	if (!SaberMeshComponent.IsValid() && GetOwner())
	{
		SaberMeshComponent = GetOwner()->GetRootComponent();
	}

	EnsureRuntimeComponents();
	UpdateNiagaraAndLightParameters(0.0f);
}

void ULightsaberVFXComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	ActiveScorchDecals.Empty();
	Super::EndPlay(EndPlayReason);
}

void ULightsaberVFXComponent::InitializeSaberMesh(USceneComponent* InSaberMesh, FName InBaseSocket, FName InTipSocket)
{
	SaberMeshComponent = InSaberMesh;
	BladeBaseSocketName = InBaseSocket;
	BladeTipSocketName = InTipSocket;
	bHasPreviousTipLocation = false;

	EnsureRuntimeComponents();

	if (SaberMeshComponent.IsValid())
	{
		const FAttachmentTransformRules AttachRules(EAttachmentRule::SnapToTarget, EAttachmentRule::SnapToTarget, EAttachmentRule::KeepRelative, false);

		if (BladeNiagaraComp)
		{
			BladeNiagaraComp->AttachToComponent(SaberMeshComponent.Get(), AttachRules, BladeBaseSocketName);
		}
		if (RibbonNiagaraComp)
		{
			RibbonNiagaraComp->AttachToComponent(SaberMeshComponent.Get(), AttachRules, BladeTipSocketName);
		}
		if (RainSteamNiagaraComp)
		{
			RainSteamNiagaraComp->AttachToComponent(SaberMeshComponent.Get(), AttachRules, BladeBaseSocketName);
		}
		if (BladePointLight)
		{
			BladePointLight->AttachToComponent(SaberMeshComponent.Get(), AttachRules, BladeBaseSocketName);
		}
	}
}

void ULightsaberVFXComponent::EnsureRuntimeComponents()
{
	AActor* OwnerActor = GetOwner();
	if (!OwnerActor)
	{
		return;
	}

	USceneComponent* AttachTarget = SaberMeshComponent.IsValid() ? SaberMeshComponent.Get() : OwnerActor->GetRootComponent();
	if (!AttachTarget)
	{
		return;
	}

	const FAttachmentTransformRules AttachRules(EAttachmentRule::SnapToTarget, EAttachmentRule::SnapToTarget, EAttachmentRule::KeepRelative, false);

	if (!BladeNiagaraComp && BladeNiagaraSystem)
	{
		BladeNiagaraComp = UNiagaraFunctionLibrary::SpawnSystemAttached(
			BladeNiagaraSystem,
			AttachTarget,
			BladeBaseSocketName,
			FVector::ZeroVector,
			FRotator::ZeroRotator,
			EAttachLocation::SnapToTarget,
			false,
			false);
	}

	if (!RibbonNiagaraComp && RibbonNiagaraSystem)
	{
		RibbonNiagaraComp = UNiagaraFunctionLibrary::SpawnSystemAttached(
			RibbonNiagaraSystem,
			AttachTarget,
			BladeTipSocketName,
			FVector::ZeroVector,
			FRotator::ZeroRotator,
			EAttachLocation::SnapToTarget,
			false,
			false);
	}

	if (!RainSteamNiagaraComp && RainSteamNiagaraSystem)
	{
		RainSteamNiagaraComp = UNiagaraFunctionLibrary::SpawnSystemAttached(
			RainSteamNiagaraSystem,
			AttachTarget,
			BladeBaseSocketName,
			FVector::ZeroVector,
			FRotator::ZeroRotator,
			EAttachLocation::SnapToTarget,
			false,
			false);
	}

	if (!BladePointLight)
	{
		BladePointLight = NewObject<UPointLightComponent>(OwnerActor, TEXT("SaberLumenPointLight"));
		if (BladePointLight)
		{
			BladePointLight->RegisterComponent();
			BladePointLight->AttachToComponent(AttachTarget, AttachRules, BladeBaseSocketName);
			BladePointLight->SetIntensityUnits(ELightUnits::Candelas);
			BladePointLight->SetIntensity(0.0f);
			BladePointLight->SetAttenuationRadius(BladeLightAttenuationRadius);
			BladePointLight->SetLightColor(KyberColor);
			BladePointLight->SetSourceRadius(3.5f);
			BladePointLight->SetSourceLength(DefaultBladeLength);
			BladePointLight->SetCastShadows(true);
			BladePointLight->SetVolumetricScatteringIntensity(1.35f);
			BladePointLight->SetVisibility(false);
		}
	}
}

void ULightsaberVFXComponent::IgniteBlade(bool bInstant)
{
	const bool bStateChanged = !bTargetIgnited;
	bTargetIgnited = true;
	EnsureRuntimeComponents();

	if (bInstant)
	{
		BladeExtensionAlpha = 1.0f;
	}

	if (BladeNiagaraComp && !BladeNiagaraComp->IsActive())
	{
		BladeNiagaraComp->Activate(true);
	}
	if (RibbonNiagaraComp && !RibbonNiagaraComp->IsActive())
	{
		RibbonNiagaraComp->Activate(true);
	}
	if (BladePointLight)
	{
		BladePointLight->SetVisibility(true);
	}

	if (bStateChanged)
	{
		OnBladeStateChanged.Broadcast(true);
	}
}

void ULightsaberVFXComponent::RetractBlade(bool bInstant)
{
	const bool bStateChanged = bTargetIgnited;
	bTargetIgnited = false;

	if (bInstant)
	{
		BladeExtensionAlpha = 0.0f;
		if (BladeNiagaraComp)
		{
			BladeNiagaraComp->Deactivate();
		}
		if (RibbonNiagaraComp)
		{
			RibbonNiagaraComp->Deactivate();
		}
		if (RainSteamNiagaraComp)
		{
			RainSteamNiagaraComp->Deactivate();
		}
		if (BladePointLight)
		{
			BladePointLight->SetIntensity(0.0f);
			BladePointLight->SetVisibility(false);
		}
	}

	if (bStateChanged)
	{
		OnBladeStateChanged.Broadcast(false);
	}
}

void ULightsaberVFXComponent::ToggleBlade()
{
	if (bTargetIgnited)
	{
		RetractBlade(false);
	}
	else
	{
		IgniteBlade(false);
	}
}

void ULightsaberVFXComponent::SetKyberColor(const FLinearColor& NewColor)
{
	KyberColor = NewColor;

	if (BladeNiagaraComp)
	{
		BladeNiagaraComp->SetColorParameter(SaberVFXParams::KyberColor, KyberColor);
	}
	if (RibbonNiagaraComp)
	{
		RibbonNiagaraComp->SetColorParameter(SaberVFXParams::KyberColor, KyberColor);
	}
	if (BladePointLight)
	{
		BladePointLight->SetLightColor(KyberColor);
	}
}

void ULightsaberVFXComponent::SetBladeStyle(EKyberBladeStyle NewStyle)
{
	BladeStyle = NewStyle;
	if (BladeNiagaraComp)
	{
		const float UnstableValue = (BladeStyle == EKyberBladeStyle::Unstable || BladeStyle == EKyberBladeStyle::Crossguard) ? 1.0f : 0.0f;
		BladeNiagaraComp->SetFloatParameter(SaberVFXParams::UnstableIntensity, UnstableValue);
	}
}

void ULightsaberVFXComponent::SetWeatherWetness(float WetnessAlpha)
{
	WeatherWetnessAlpha = FMath::Clamp(WetnessAlpha, 0.0f, 1.0f);
}

void ULightsaberVFXComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	UpdateBladeExtension(DeltaTime);
	UpdateNiagaraAndLightParameters(DeltaTime);
	UpdateScorchDecals(DeltaTime);
}

void ULightsaberVFXComponent::UpdateBladeExtension(float DeltaTime)
{
	if (bTargetIgnited)
	{
		if (BladeExtensionAlpha < 1.0f)
		{
			const float Rate = (IgnitionDuration > KINDA_SMALL_NUMBER) ? (1.0f / IgnitionDuration) : 100.0f;
			BladeExtensionAlpha = FMath::Clamp(BladeExtensionAlpha + DeltaTime * Rate, 0.0f, 1.0f);
		}
	}
	else
	{
		if (BladeExtensionAlpha > 0.0f)
		{
			const float Rate = (RetractionDuration > KINDA_SMALL_NUMBER) ? (1.0f / RetractionDuration) : 100.0f;
			BladeExtensionAlpha = FMath::Clamp(BladeExtensionAlpha - DeltaTime * Rate, 0.0f, 1.0f);

			if (BladeExtensionAlpha <= KINDA_SMALL_NUMBER)
			{
				BladeExtensionAlpha = 0.0f;
				if (BladeNiagaraComp)
				{
					BladeNiagaraComp->Deactivate();
				}
				if (RibbonNiagaraComp)
				{
					RibbonNiagaraComp->Deactivate();
				}
				if (RainSteamNiagaraComp)
				{
					RainSteamNiagaraComp->Deactivate();
				}
				if (BladePointLight)
				{
					BladePointLight->SetIntensity(0.0f);
					BladePointLight->SetVisibility(false);
				}
			}
		}
	}
}

void ULightsaberVFXComponent::UpdateNiagaraAndLightParameters(float DeltaTime)
{
	const FVector CurrentTip = GetBladeTipWorldLocation();
	const FVector CurrentBase = GetBladeBaseWorldLocation();

	if (bHasPreviousTipLocation && DeltaTime > KINDA_SMALL_NUMBER)
	{
		const float InstantVelocity = FVector::Dist(CurrentTip, PreviousTipWorldLocation) / DeltaTime;
		CurrentTipVelocity = FMath::FInterpTo(CurrentTipVelocity, InstantVelocity, DeltaTime, 18.0f);
	}
	else
	{
		CurrentTipVelocity = 0.0f;
	}

	PreviousTipWorldLocation = CurrentTip;
	bHasPreviousTipLocation = true;

	// Smooth ease-out curve for crisp visual plasma extension
	const float SmoothExtension = FMath::InterpEaseOut(0.0f, 1.0f, BladeExtensionAlpha, 2.2f);
	const float CurrentLength = DefaultBladeLength * SmoothExtension;
	const float VelocityAlpha = FMath::Clamp(CurrentTipVelocity / FMath::Max(MaxVelocityForRibbon, 1.0f), 0.0f, 1.0f);
	const float ComputedRibbonWidth = FMath::Lerp(RibbonMinWidth, RibbonMaxWidth, VelocityAlpha) * SmoothExtension;
	const float UnstableValue = (BladeStyle == EKyberBladeStyle::Unstable || BladeStyle == EKyberBladeStyle::Crossguard) ? 1.0f : 0.0f;

	if (BladeNiagaraComp)
	{
		BladeNiagaraComp->SetFloatParameter(SaberVFXParams::BladeExtension, SmoothExtension);
		BladeNiagaraComp->SetFloatParameter(SaberVFXParams::BladeLength, CurrentLength);
		BladeNiagaraComp->SetColorParameter(SaberVFXParams::KyberColor, KyberColor);
		BladeNiagaraComp->SetColorParameter(SaberVFXParams::CoreColor, CoreColor);
		BladeNiagaraComp->SetFloatParameter(SaberVFXParams::BladeTipVelocity, CurrentTipVelocity);
		BladeNiagaraComp->SetFloatParameter(SaberVFXParams::UnstableIntensity, UnstableValue);
	}

	if (RibbonNiagaraComp)
	{
		RibbonNiagaraComp->SetFloatParameter(SaberVFXParams::BladeExtension, SmoothExtension);
		RibbonNiagaraComp->SetFloatParameter(SaberVFXParams::BladeTipVelocity, CurrentTipVelocity);
		RibbonNiagaraComp->SetFloatParameter(SaberVFXParams::RibbonWidth, ComputedRibbonWidth);
		RibbonNiagaraComp->SetColorParameter(SaberVFXParams::KyberColor, KyberColor);
	}

	if (RainSteamNiagaraComp)
	{
		const bool bShouldSteam = (SmoothExtension > 0.25f) && (WeatherWetnessAlpha > 0.15f);
		if (bShouldSteam && !RainSteamNiagaraComp->IsActive())
		{
			RainSteamNiagaraComp->Activate(true);
		}
		else if (!bShouldSteam && RainSteamNiagaraComp->IsActive())
		{
			RainSteamNiagaraComp->Deactivate();
		}

		if (bShouldSteam)
		{
			RainSteamNiagaraComp->SetFloatParameter(SaberVFXParams::WetnessRate, WeatherWetnessAlpha * SmoothExtension);
			RainSteamNiagaraComp->SetFloatParameter(SaberVFXParams::BladeLength, CurrentLength);
		}
	}

	if (BladePointLight && SmoothExtension > KINDA_SMALL_NUMBER)
	{
		FlickerTimeAccumulator += DeltaTime;
		const float UnstableBoost = (UnstableValue > 0.5f) ? 2.2f : 1.0f;
		const float FlickerWave =
			FMath::Sin(FlickerTimeAccumulator * LightFlickerFrequency * UnstableBoost) * 0.6f +
			FMath::Sin(FlickerTimeAccumulator * LightFlickerFrequency * 1.73f * UnstableBoost) * 0.4f;

		const float IntensityMultiplier = 1.0f + (FlickerWave * LightFlickerAmplitude * UnstableBoost);
		BladePointLight->SetIntensity(BladeLightIntensity * SmoothExtension * IntensityMultiplier);
		BladePointLight->SetSourceLength(FMath::Max(10.0f, CurrentLength));

		const FVector BladeMidPoint = FMath::Lerp(CurrentBase, CurrentTip, 0.5f * SmoothExtension);
		BladePointLight->SetWorldLocation(BladeMidPoint);
	}
}

void ULightsaberVFXComponent::HandleSurfaceCollision(const FHitResult& HitResult, float ImpactVelocity)
{
	if (!HitResult.bBlockingHit || BladeExtensionAlpha < 0.2f)
	{
		return;
	}

	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	const FVector ImpactPoint = HitResult.ImpactPoint;
	const FVector ImpactNormal = HitResult.ImpactNormal.GetSafeNormal();
	const FRotator SparkRotation = ImpactNormal.Rotation();

	// 1. Spawn surface-appropriate Niagara sparks
	if (UNiagaraSystem* SparksSystem = SelectSparksSystemForSurface(HitResult))
	{
		UNiagaraComponent* SparksComp = UNiagaraFunctionLibrary::SpawnSystemAtLocation(
			World,
			SparksSystem,
			ImpactPoint,
			SparkRotation,
			FVector::OneVector,
			true,
			true,
			ENCPoolMethod::AutoRelease);

		if (SparksComp)
		{
			const float NormalizedForce = FMath::Clamp(ImpactVelocity / 900.0f, 0.25f, 2.0f);
			SparksComp->SetFloatParameter(SaberVFXParams::ImpactIntensity, NormalizedForce);
			SparksComp->SetColorParameter(SaberVFXParams::KyberColor, KyberColor);
		}
	}

	// 2. Spawn incandescent scorch decal (skip water / non-solid surfaces)
	EPhysicalSurface SurfaceType = UPhysicalMaterial::DetermineSurfaceType(HitResult.PhysMaterial.Get());
	if (SurfaceType != SurfaceType5) // SurfaceType5 = Water
	{
		SpawnScorchDecalInternal(HitResult);
	}
}

void ULightsaberVFXComponent::SpawnScorchDecalInternal(const FHitResult& HitResult)
{
	if (!ScorchDecalMaterial)
	{
		return;
	}

	const FVector ImpactPoint = HitResult.ImpactPoint;
	if (FVector::DistSquared(ImpactPoint, LastScorchSpawnLocation) < FMath::Square(MinScorchSpacing))
	{
		return;
	}

	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	// Enforce decal pool budget by removing the oldest scorch entry
	if (ActiveScorchDecals.Num() >= MaxActiveScorchDecals)
	{
		if (ActiveScorchDecals[0].DecalComponent.IsValid())
		{
			ActiveScorchDecals[0].DecalComponent->DestroyComponent();
		}
		ActiveScorchDecals.RemoveAt(0);
	}

	const FVector ImpactNormal = HitResult.ImpactNormal.GetSafeNormal();
	FRotator DecalRotation = (-ImpactNormal).Rotation();
	DecalRotation.Roll = FMath::FRandRange(0.0f, 360.0f);

	UDecalComponent* SpawnedDecal = nullptr;
	if (HitResult.Component.IsValid())
	{
		SpawnedDecal = UGameplayStatics::SpawnDecalAttached(
			ScorchDecalMaterial,
			ScorchDecalSize,
			HitResult.Component.Get(),
			HitResult.BoneName,
			ImpactPoint,
			DecalRotation,
			EAttachLocation::KeepWorldPosition,
			ScorchDecalLifeSpan);
	}
	else
	{
		SpawnedDecal = UGameplayStatics::SpawnDecalAtLocation(
			World,
			ScorchDecalMaterial,
			ScorchDecalSize,
			ImpactPoint,
			DecalRotation,
			ScorchDecalLifeSpan);
	}

	if (!SpawnedDecal)
	{
		return;
	}

	UMaterialInstanceDynamic* MID = SpawnedDecal->CreateDynamicMaterialInstance();
	if (MID)
	{
		MID->SetScalarParameterValue(SaberVFXParams::HeatIntensity, 1.0f);
		MID->SetVectorParameterValue(SaberVFXParams::KyberColor, KyberColor);
	}

	FActiveScorchDecal NewEntry;
	NewEntry.DecalComponent = SpawnedDecal;
	NewEntry.DynamicMaterial = MID;
	NewEntry.WorldLocation = ImpactPoint;
	NewEntry.ElapsedTime = 0.0f;
	NewEntry.CooldownDuration = FMath::Max(0.5f, ScorchCooldownDuration);
	NewEntry.InitialHeat = 1.0f;

	ActiveScorchDecals.Add(NewEntry);
	LastScorchSpawnLocation = ImpactPoint;

	OnSaberScorchSpawned.Broadcast(ImpactPoint, ImpactNormal);
}

void ULightsaberVFXComponent::UpdateScorchDecals(float DeltaTime)
{
	for (int32 Index = ActiveScorchDecals.Num() - 1; Index >= 0; --Index)
	{
		FActiveScorchDecal& Entry = ActiveScorchDecals[Index];

		if (!Entry.DecalComponent.IsValid() || !Entry.DynamicMaterial)
		{
			ActiveScorchDecals.RemoveAtSwap(Index);
			continue;
		}

		Entry.ElapsedTime += DeltaTime;
		const float NormalizedProgress = FMath::Clamp(Entry.ElapsedTime / Entry.CooldownDuration, 0.0f, 1.0f);

		// Realistic black-body cooling: drops rapidly from white-hot to orange, lingers in dull red
		const float HeatValue = Entry.InitialHeat * FMath::Pow(1.0f - NormalizedProgress, 1.6f);
		Entry.DynamicMaterial->SetScalarParameterValue(SaberVFXParams::HeatIntensity, HeatValue);

		if (NormalizedProgress >= 1.0f)
		{
			Entry.DynamicMaterial->SetScalarParameterValue(SaberVFXParams::HeatIntensity, 0.0f);
			// Decal remains as a cold charred groove until ScorchDecalLifeSpan expires; stop ticking it
			ActiveScorchDecals.RemoveAtSwap(Index);
		}
	}
}

void ULightsaberVFXComponent::SpawnSaberClashVFX(const FVector& ClashLocation, const FVector& ClashNormal, float ClashIntensity)
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	UNiagaraSystem* SystemToSpawn = ClashFlareNiagaraSystem ? ClashFlareNiagaraSystem.Get() : MetalSparksNiagaraSystem.Get();
	if (!SystemToSpawn)
	{
		return;
	}

	UNiagaraComponent* ClashComp = UNiagaraFunctionLibrary::SpawnSystemAtLocation(
		World,
		SystemToSpawn,
		ClashLocation,
		ClashNormal.GetSafeNormal().Rotation(),
		FVector::OneVector,
		true,
		true,
		ENCPoolMethod::AutoRelease);

	if (ClashComp)
	{
		ClashComp->SetFloatParameter(SaberVFXParams::ImpactIntensity, FMath::Clamp(ClashIntensity, 0.25f, 3.0f));
		ClashComp->SetColorParameter(SaberVFXParams::KyberColor, KyberColor);
	}
}

void ULightsaberVFXComponent::SpawnForceDistortionWave(const FVector& Origin, float Radius, float Strength)
{
	UWorld* World = GetWorld();
	if (!World || !ForceDistortionNiagaraSystem)
	{
		return;
	}

	UNiagaraComponent* DistortionComp = UNiagaraFunctionLibrary::SpawnSystemAtLocation(
		World,
		ForceDistortionNiagaraSystem,
		Origin,
		FRotator::ZeroRotator,
		FVector::OneVector,
		true,
		true,
		ENCPoolMethod::AutoRelease);

	if (DistortionComp)
	{
		DistortionComp->SetFloatParameter(SaberVFXParams::DistortionRadius, FMath::Max(50.0f, Radius));
		DistortionComp->SetFloatParameter(SaberVFXParams::DistortionStrength, FMath::Clamp(Strength, 0.1f, 3.0f));
	}
}

UNiagaraSystem* ULightsaberVFXComponent::SelectSparksSystemForSurface(const FHitResult& HitResult) const
{
	const EPhysicalSurface SurfaceType = UPhysicalMaterial::DetermineSurfaceType(HitResult.PhysMaterial.Get());
	switch (SurfaceType)
	{
	case SurfaceType2: // Stone
	case SurfaceType7: // SandDust
		return StoneSparksNiagaraSystem ? StoneSparksNiagaraSystem.Get() : MetalSparksNiagaraSystem.Get();
	case SurfaceType1: // Metal
	case SurfaceType8: // BeskarCortosis
	default:
		return MetalSparksNiagaraSystem ? MetalSparksNiagaraSystem.Get() : StoneSparksNiagaraSystem.Get();
	}
}

FVector ULightsaberVFXComponent::GetBladeBaseWorldLocation() const
{
	if (SaberMeshComponent.IsValid())
	{
		if (SaberMeshComponent->DoesSocketExist(BladeBaseSocketName))
		{
			return SaberMeshComponent->GetSocketLocation(BladeBaseSocketName);
		}
		return SaberMeshComponent->GetComponentLocation();
	}
	return GetOwner() ? GetOwner()->GetActorLocation() : FVector::ZeroVector;
}

FVector ULightsaberVFXComponent::GetBladeTipWorldLocation() const
{
	if (SaberMeshComponent.IsValid())
	{
		if (SaberMeshComponent->DoesSocketExist(BladeTipSocketName))
		{
			return SaberMeshComponent->GetSocketLocation(BladeTipSocketName);
		}
		return GetBladeBaseWorldLocation() + SaberMeshComponent->GetUpVector() * DefaultBladeLength;
	}
	return GetBladeBaseWorldLocation() + FVector(0.0f, 0.0f, DefaultBladeLength);
}
