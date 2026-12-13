#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "MPHUDWidget.generated.h"

UCLASS()
class UE_1201_API UMPHUDWidget : public UUserWidget
{
	GENERATED_BODY()
	
public :
	void SetTimerText(int32 seconds);
	void SetCoins(int32 coins);
	void SetScoreboard(const FString& text);
	void SetCenterMessage(const FText& text);
	void ShowPopup(const FText& text);
	void SetStreak(int32 streak);

protected :
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<class UTextBlock> Text_Timer;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<class UTextBlock> Text_Coins;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<class UTextBlock> Text_Scoreboard;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<class UTextBlock> Text_Center;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<class UTextBlock> Text_Popup;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<class UTextBlock> Text_Streak;

private :
	struct FTimerHandle PopupTimerHandle;
	struct FTimerHandle StreakTimerHandle;
};
