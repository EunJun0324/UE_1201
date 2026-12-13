#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "MPPlayerState.generated.h"

DECLARE_MULTICAST_DELEGATE_OneParam(FOnCoinsChanged, int32);

UCLASS()
class UE_1201_API AMPPlayerState : public APlayerState
{
	GENERATED_BODY()
	
public :
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

protected :
	virtual void BeginPlay() override;

public :
	void AddCoins(int32 delta);
	void ResetCoins();

public:
	FOnCoinsChanged OnCoinsChanged;

protected :
	UFUNCTION()
	void OnRep_Coins();

protected :
	UPROPERTY(ReplicatedUsing = OnRep_Coins)
	int32 Coins = 0;

public :
	FORCEINLINE const int32& GetCoins() const { return Coins; }
};
