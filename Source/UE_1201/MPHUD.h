#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "MPGameState.h"
#include "MPHUD.generated.h"

UCLASS()
class UE_1201_API AMPHUD : public AHUD
{
	GENERATED_BODY()
	
protected:
	virtual void BeginPlay() override;

public :
	void ShowCoinPopup(int32 amount);
	void SetStreak(int32 streak);

private :
	void TryBindToGameData();

	void HandleMatchStateChanged(EMPMatchState newState);
	void HandleRemainingTimeChanged(int32 newTime);
	void HandleCoinsChanged(int32 newCoins);

	void RefreshMatchInfo();
	void RefreshScoreboard();

protected :
	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<class UMPHUDWidget> HUDWidgetClass;

	UPROPERTY()
	TObjectPtr<UMPHUDWidget> HUDWidget;

private :
	struct FTimerHandle BindTimerHandle;
	bool bGameStateBound     = false;
	bool bPlayerStartedBound = false;

};
