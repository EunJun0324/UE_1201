#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "MPGameState.generated.h"

UENUM(BlueprintType)
enum class EMPMatchState : uint8
{
	WATING,
	COUNTDOWN,
	PLAYING,
	FINISHED,
};

DECLARE_MULTICAST_DELEGATE_OneParam(FOnMatchStateChanged, EMPMatchState);
DECLARE_MULTICAST_DELEGATE_OneParam(FOnRemainingTimeChanged, int32);
DECLARE_MULTICAST_DELEGATE(FOnScoreBoardChanged);



UCLASS()
class UE_1201_API AMPGameState : public AGameStateBase
{
	GENERATED_BODY()
	
public :
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	virtual void AddPlayerState(class APlayerState* PlayerState) override;
	virtual void RemovePlayerState(class APlayerState* PlayerState) override;

protected :
	virtual void BeginPlay() override;

protected :
	UFUNCTION()
	void OnRep_MatchState();

	UFUNCTION()
	void OnRep_RemainingTime();

public :
	void SetMatchState(EMPMatchState newState);
	void SetRemainingTime(int32 newTime);
	void SetWinners(const TArray<class AMPPlayerState*>& inWinners);
	TArray<class AMPPlayerState*> GetPlayerStateSortedByCoins() const;

public :
	FOnMatchStateChanged OnMatchStateChanged;
	FOnRemainingTimeChanged OnRemainingTimeChanged;
	FOnScoreBoardChanged OnScoreboardChanged;

protected :
	UPROPERTY(ReplicatedUsing = OnRep_MatchState)
	EMPMatchState MatchState = EMPMatchState::WATING;

	UPROPERTY(ReplicatedUsing = OnRep_RemainingTime)
	int32 RemainingTime = 0;

	UPROPERTY(Replicated)
	TArray<TObjectPtr<AMPPlayerState>> Winners;

public :
	FORCEINLINE EMPMatchState                             GetMatchState()    const { return                           MatchState; }
	FORCEINLINE const int32&                              GetRemainingTime() const { return                        RemainingTime; }
	FORCEINLINE bool                                      IsPlaying()        const { return MatchState == EMPMatchState::PLAYING; }
	FORCEINLINE const TArray<TObjectPtr<AMPPlayerState>>& GetWinners()       const { return                              Winners; }

};
