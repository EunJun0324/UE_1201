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

public :
	void ResetCoin();

protected :
	UFUNCTION()
	void OnRep_IsActive();

	UFUNCTION()
	void OnCoinBeginOverlap(UPrimitiveComponent* overlappedComponent, AActor* otherActor, UPrimitiveComponent* otherComp, int32 otherBodyIndex, bool bFromSweep, const FHitResult& sweepResult);

	UFUNCTION(NetMulticast, Unreliable)
	void Multicast_PlayPickupEffect();

private :
	void SetCoinActive(bool bNewActive);

protected :
	UPROPERTY(VisibleAnywhere, Category = "Coin")
	TObjectPtr<class USphereComponent> Collision;

	UPROPERTY(VisibleAnywhere, Category = "Coin")
	TObjectPtr<class UStaticMeshComponent> Mesh;

	UPROPERTY(VisibleAnywhere, Category = "Coin")
	TObjectPtr<class URotatingMovementComponent> Rotator;

	UPROPERTY(EditAnywhere, Category = "Coin")
	int32 CoinValue = 1;

	UPROPERTY(EditAnywhere, Category = "Coin")
	float RespawnDelay = 5.f;

	UPROPERTY(EditAnywhere, Category = "Coin")
	FLinearColor CoinColor = FLinearColor::Yellow;

	UPROPERTY(EditAnywhere, Category = "Coin")
	TObjectPtr<class USoundCue> PickupSound;

	UPROPERTY(ReplicatedUsing = OnRep_IsActive)
	bool bIsActive = true;

private :
	struct FTimerHandle RespawnTimerHandle;

public:
	FORCEINLINE int32 GetCoinValue() const { return CoinValue; }
};
