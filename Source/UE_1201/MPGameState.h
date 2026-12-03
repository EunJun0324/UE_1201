#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "MPGameState.generated.h"

UCLASS()
class UE_1201_API AMPGameState : public AGameStateBase
{
	GENERATED_BODY()
	
protected :
	virtual void BeginPlay() override;
};
