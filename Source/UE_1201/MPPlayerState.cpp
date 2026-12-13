#include "MPPlayerState.h"
#include "MPLogHelpers.h"
#include "MPGameState.h"
#include "Net/UnrealNetwork.h"

void AMPPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AMPPlayerState, Coins);
}

void AMPPlayerState::BeginPlay()
{
	Super::BeginPlay();

	MP_LOG(TEXT("BeginPlay	PlayerName=%s"), *GetPlayerName());
}

void AMPPlayerState::AddCoins(int32 delta)
{
	if (!HasAuthority()) return;

	Coins = FMath::Max(0, Coins + delta);

	ForceNetUpdate();

	OnRep_Coins();
}

void AMPPlayerState::ResetCoins()
{
	if (!HasAuthority()) return;
	
	Coins = 0;

	ForceNetUpdate();

	OnRep_Coins();
}

void AMPPlayerState::OnRep_Coins()
{
	MP_LOG(TEXT("%s Coins = %d"), *GetPlayerName(), Coins);

	OnCoinsChanged.Broadcast(Coins);

	if (AMPGameState* gameState = GetWorld()->GetGameState<AMPGameState>())
	{ gameState->OnScoreboardChanged.Broadcast(); }
}
