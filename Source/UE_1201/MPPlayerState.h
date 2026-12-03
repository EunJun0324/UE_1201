#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "MPPlayerState.generated.h"

UCLASS()
class UE_1201_API AMPPlayerState : public APlayerState
{
	GENERATED_BODY()
	

protected :
	virtual void BeginPlay() override;
};
