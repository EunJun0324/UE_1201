#include "MPPlayerController.h"
#include "MPLogHelpers.h"

void AMPPlayerController::BeginPlay()
{
	Super::BeginPlay();

	MP_LOG(TEXT("BeginPlay	IsLocalContoller=%s"), IsLocalController() ? TEXT("true") : TEXT("False"));
}

void AMPPlayerController::Client_SetInputLocked_Implementation(bool bLocked)
{
	bInputLocked = bLocked;
	MP_LOG(TEXT("Input %s"), bLocked ? TEXT("LOCKED") : TEXT("UNLOCKED"));
}
