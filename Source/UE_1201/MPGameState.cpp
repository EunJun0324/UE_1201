#include "MPGameState.h"
#include "MPLogHelpers.h"
#include "MPPlayerState.h"
#include "Net/UnrealNetwork.h"

void AMPGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AMPGameState,    MatchState);
	DOREPLIFETIME(AMPGameState, RemainingTime);
	DOREPLIFETIME(AMPGameState,       Winners);
}

void AMPGameState::AddPlayerState(APlayerState* PlayerState)
{
	Super::AddPlayerState(PlayerState);
	OnScoreboardChanged.Broadcast();
}

void AMPGameState::RemovePlayerState(APlayerState* PlayerState)
{
	Super::RemovePlayerState(PlayerState);
	OnScoreboardChanged.Broadcast();
}

void AMPGameState::BeginPlay()
{
	Super::BeginPlay();

	MP_LOG(TEXT("BeginPlay"));
}

void AMPGameState::OnRep_MatchState()
{
	MP_LOG(TEXT("MatchState -> %s"), *UEnum::GetValueAsString(MatchState));

	OnMatchStateChanged.Broadcast(MatchState);
}

void AMPGameState::OnRep_RemainingTime()
{
	OnRemainingTimeChanged.Broadcast(RemainingTime);
}

void AMPGameState::SetMatchState(EMPMatchState newState)
{
	if (!HasAuthority()) return;

	MatchState = newState;
	OnRep_MatchState();
}

void AMPGameState::SetRemainingTime(int32 newTime)
{
	if (!HasAuthority()) return;

	RemainingTime = newTime;
	OnRep_RemainingTime();
}

void AMPGameState::SetWinners(const TArray<class AMPPlayerState*>& inWinners)
{
	if (!HasAuthority()) return;

	Winners.Reset();

	for (AMPPlayerState* playerState : inWinners)
	{ Winners.Add(playerState); }
}

TArray<class AMPPlayerState*> AMPGameState::GetPlayerStateSortedByCoins() const
{
	TArray<class AMPPlayerState*> result;

	for (APlayerState* playerState : PlayerArray)
	{
		if (AMPPlayerState* mpPlayerState = Cast<AMPPlayerState>(playerState))
		{ result.Add(mpPlayerState); }
	}

	result.Sort([](const AMPPlayerState& a, const AMPPlayerState& b)
		{
			return a.GetCoins() > b.GetCoins();
		});

	return result;
}
