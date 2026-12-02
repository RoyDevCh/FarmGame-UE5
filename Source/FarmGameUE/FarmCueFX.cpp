#include "FarmCueFX.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraSystem.h"
#include "Engine/Engine.h"
#include "Engine/PointLight.h"
#include "Components/PointLightComponent.h"

namespace
{
	UNiagaraSystem* LoadSystem(const TCHAR* Path)
	{
		static TMap<FString, UNiagaraSystem*> Cache;
		const FString Key(Path);
		if (UNiagaraSystem** Found = Cache.Find(Key)) return *Found;
		UNiagaraSystem* System = LoadObject<UNiagaraSystem>(nullptr, Path);
		Cache.Add(Key, System);
		return System;
	}
}

void FarmCueFX::SpawnBurst(const UObject* WorldContext, const FVector& Location, float Scale, bool bExplosion, const FLinearColor& Color)
{
	const TCHAR* Path = bExplosion
		? TEXT("/Niagara/DefaultAssets/Templates/Systems/SimpleExplosion.SimpleExplosion")
		: TEXT("/Niagara/DefaultAssets/Templates/Systems/RadialBurst.RadialBurst");
	UNiagaraSystem* System = LoadSystem(Path);
	UE_LOG(LogTemp, Log, TEXT("FarmGame: cue fx %s at %s"), System ? TEXT("ok") : TEXT("missing"), *Location.ToCompactString());
	if (System)
	{
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(WorldContext, System, Location, FRotator::ZeroRotator, FVector(FMath::Max(0.05f, Scale)));
	}

	if (UWorld* World = GEngine ? GEngine->GetWorldFromContextObject(WorldContext, EGetWorldErrorMode::LogAndReturnNull) : nullptr)
	{
		FActorSpawnParameters Params;
		Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		APointLight* Flash = World->SpawnActor<APointLight>(APointLight::StaticClass(), Location, FRotator::ZeroRotator, Params);
		if (Flash && Flash->PointLightComponent)
		{
			Flash->SetLightColor(Color);
			Flash->PointLightComponent->SetIntensity(FMath::Lerp(1200.f, 4000.f, FMath::Clamp(Scale, 0.f, 1.f)));
			Flash->PointLightComponent->SetAttenuationRadius(260.f + 220.f * Scale);
			Flash->SetLifeSpan(0.22f);
		}
	}
}
