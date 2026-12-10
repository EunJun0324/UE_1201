#include "MPPlayerState.h"
#include "MPLogHelpers.h"

void AMPPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{}

void AMPPlayerState::BeginPlay()
{
	Super::BeginPlay();

	MP_LOG(TEXT("BeginPlay	PlayerName=%s"), *GetPlayerName());
}

void AMPPlayerState::AddCoins(int32 delta)
{}

void AMPPlayerState::OnRep_Coins()
{}
