#include "MPCoinCollectorComponent.h"

UMPCoinCollectorComponent::UMPCoinCollectorComponent()
{
	PrimaryComponentTick.bCanEverTick = false;

	SetIsReplicatedByDefault(true);
}


