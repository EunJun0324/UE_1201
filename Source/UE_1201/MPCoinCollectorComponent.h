// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "MPCoinCollectorComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class UE_1201_API UMPCoinCollectorComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UMPCoinCollectorComponent();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

public :
	void CollectCoin(class AMP_Coin* coin);
	class AMPHUD* GetLocalHUD() const;

protected :
	UFUNCTION()
	void OnRep_Streak();

	UFUNCTION(Client, Reliable)
	void Client_OnCoinCollected(int32 amount);

private :
	void ResetStreak();
	bool IsOwnerLocallyControllered() const;

protected :
	UPROPERTY(EditDefaultsOnly, Category = "Coin")
	float StreakWindow = 2.f;

	UPROPERTY(EditDefaultsOnly, Category = "Coin")
	int32 StreakBonusEvery = 5;

	UPROPERTY(ReplicatedUsing = OnRep_Streak)
	int32 Streak = 0;

private :
	struct FTimerHandle StreakResetTimerHandle;

public :
	FORCEINLINE const int32& GetStreak() const { return Streak; }
};
