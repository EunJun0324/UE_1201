#include "MPPlayerController.h"
#include "MPLogHelpers.h"

void AMPPlayerController::BeginPlay()
{
	Super::BeginPlay();

	MP_LOG(TEXT("BeginPlay	IsLocalContoller=%s"), IsLocalController() ? TEXT("true") : TEXT("False"));
}
