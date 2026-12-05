#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "HitTarget.generated.h"

UINTERFACE(MinimalAPI, Blueprintable)
class UHitTarget : public UInterface
{
	GENERATED_BODY()
};

class GAME_API IHitTarget
{
	GENERATED_BODY()

public:
	// 투사체에 맞았을 때 호출 (반환값: 실제 피격이 적용되었는지 여부)
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Combat")
	bool HandleProjectileHit(AActor* ProjectileInstigator);
};