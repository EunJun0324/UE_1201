#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "MPGameMode.generated.h"


UCLASS()
class UE_1201_API AMPGameMode : public AGameModeBase
{
	GENERATED_BODY()
	
public :
	AMPGameMode();

	virtual void PostLogin(class APlayerController* newPlayer) override;

protected :
	virtual void BeginPlay() override;
};
