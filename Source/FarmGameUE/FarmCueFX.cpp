#include "FarmCueFX.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraSystem.h"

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

void FarmCueFX::SpawnBurst(const UObject* WorldContext, const FVector& Location, float Scale, bool bExplosion)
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
}
