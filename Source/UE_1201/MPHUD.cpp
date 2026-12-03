#include "MPHUD.h"
#include "MPLogHelpers.h"

void AMPHUD::BeginPlay()
{
	Super::BeginPlay();

	MP_LOG(TEXT("BeginPlay	Owner=%s"), *GetNameSafe(GetOwningPlayerController()));
}
