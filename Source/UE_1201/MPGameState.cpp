#include "MPGameState.h"
#include "MPLogHelpers.h"

void AMPGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
}

void AMPGameState::BeginPlay()
{
	Super::BeginPlay();

	MP_LOG(TEXT("BeginPlay"));
}

void AMPGameState::OnRep_MatchState()
{
}

void AMPGameState::OnRep_RemainingTime()
{
}

void AMPGameState::SetMatchState(EMPMatchState newState)
{
}

void AMPGameState::SetRemaingTime(int32 newTime)
{
}
