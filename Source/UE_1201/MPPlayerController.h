#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "MPPlayerController.generated.h"

UCLASS()
class UE_1201_API AMPPlayerController : public APlayerController
{
	GENERATED_BODY()
	
protected :
	virtual void BeginPlay() override;

public :
	UFUNCTION(Client, Reliable)
	void Client_SetInputLocked(bool bLocked);

private :
	bool bInputLocked = false;

public :
	FORCEINLINE bool IsInputLocked() const { return bInputLocked; }
};
