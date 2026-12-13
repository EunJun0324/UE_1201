#include "MPHUDWidget.h"
#include "Components/Textblock.h"
#include "TimerManager.h"

void UMPHUDWidget::SetTimerText(int32 seconds)
{
	Text_Timer->SetText(FText::FromString(FString::Printf(TEXT("%d:%02d"), seconds / 60, seconds % 60)));
}

void UMPHUDWidget::SetCoins(int32 coins)
{
	Text_Coins->SetText(FText::FromString(FString::Printf(TEXT("Coins : %d"), coins)));
}

void UMPHUDWidget::SetScoreboard(const FString& text)
{
	Text_Scoreboard->SetText(FText::FromString(text));
}

void UMPHUDWidget::SetCenterMessage(const FText& text)
{
	Text_Center->SetText(text);
}

void UMPHUDWidget::ShowPopup(const FText& text)
{
	if (!Text_Popup) return;

	Text_Popup->SetText(text);
	Text_Popup->SetVisibility(ESlateVisibility::HitTestInvisible);

	GetWorld()->GetTimerManager().SetTimer(PopupTimerHandle, FTimerDelegate::CreateWeakLambda(this, [this]()
		{
			Text_Popup->SetVisibility(ESlateVisibility::Collapsed);
		}), 1.f, false);
}

void UMPHUDWidget::SetStreak(int32 streak)
{
	if (!Text_Streak) return;

	if (streak < 2)
	{
		Text_Streak->SetVisibility(ESlateVisibility::Collapsed);
		return;
	}

	Text_Streak->SetText(FText::FromString(FString::Printf(TEXT("%d 연속"), streak)));
	Text_Streak->SetVisibility(ESlateVisibility::HitTestInvisible);

	GetWorld()->GetTimerManager().SetTimer(StreakTimerHandle, FTimerDelegate::CreateWeakLambda(this, [this]()
		{
			Text_Streak->SetVisibility(ESlateVisibility::Collapsed);
		}), 2.5f, false);
}
