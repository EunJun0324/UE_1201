#include "MPGameState.h"
#include "MPLogHelpers.h"

void AMPGameState::BeginPlay()
{
	Super::BeginPlay();

	MP_LOG(TEXT("BeginPlay"));
}
