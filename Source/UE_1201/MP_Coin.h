#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MP_Coin.generated.h"

UCLASS()
class UE_1201_API AMP_Coin : public AActor
{
	GENERATED_BODY()
	
public:	
	AMP_Coin();
	
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

protected:
	virtual void BeginPlay() override;

protected :
	UFUNCTION()
	void OnRep_IsActive();

	UFUNCTION()
	void OnCoinBeginOverlap(UPrimitiveComponent* overlappedComponent, AActor* otherActor, UPrimitiveComponent* otherComp, int32 otherBodyIndex, bool bFromSweep, const FHitResult& sweepResult);

	UFUNCTION(NetMulticast, Unreliable)
	void Multicast_PlayPickupEffect();

private :
	void SetCoinActive(bool bNewActive);

public:
	int32 GetCoinValue() const { return 0; }
};
