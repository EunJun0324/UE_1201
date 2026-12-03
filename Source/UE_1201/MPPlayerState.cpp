#include "MPPlayerState.h"
#include "MPLogHelpers.h"

void AMPPlayerState::BeginPlay()
{
	Super::BeginPlay();

	MP_LOG(TEXT("BeginPlay	PlayerName=%s"), *GetPlayerName());
}
