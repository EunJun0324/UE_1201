#include "MPHUD.h"
#include "MPLogHelpers.h"
#include "MPHUDWidget.h"
#include "MPPlayerState.h"
#include "TimerManager.h"

void AMPHUD::BeginPlay()
{
	Super::BeginPlay();

	MP_LOG(TEXT("BeginPlay	Owner=%s"), *GetNameSafe(GetOwningPlayerController()));

	if (HUDWidgetClass)
	{
		HUDWidget = CreateWidget<UMPHUDWidget>(GetOwningPlayerController(), HUDWidgetClass);
		HUDWidget->AddToViewport();
	}

	GetWorldTimerManager().SetTimer(BindTimerHandle, this, &AMPHUD::TryBindToGameData, 0.2f, true, 0.f);
}

void AMPHUD::ShowCoinPopup(int32 amount)
{
	if (HUDWidget)
	{
		HUDWidget->ShowPopup(FText::FromString(FString::Printf(TEXT("+%d"), amount)));
	}
}

void AMPHUD::SetStreak(int32 streak)
{
	if (HUDWidget)
	{
		HUDWidget->SetStreak(streak);
	}
}

void AMPHUD::TryBindToGameData()
{
	AMPGameState* gameState = GetWorld()->GetGameState<AMPGameState>();

	if (gameState && !bGameStateBound)
	{
		gameState->OnMatchStateChanged.AddUObject(this, &AMPHUD::HandleMatchStateChanged);
		gameState->OnRemainingTimeChanged.AddUObject(this, &AMPHUD::HandleRemainingTimeChanged);
		gameState->OnScoreboardChanged.AddUObject(this, &AMPHUD::RefreshScoreboard);

		bGameStateBound = true;
		RefreshMatchInfo();
	}

	APlayerController* playerController = GetOwningPlayerController();
	AMPPlayerState* playerState = playerController ? playerController->GetPlayerState<AMPPlayerState>() : nullptr;

	if (playerState && !bPlayerStartedBound)
	{
		playerState->OnCoinsChanged.AddUObject(this, &AMPHUD::HandleCoinsChanged);
		bPlayerStartedBound = true;
		HandleCoinsChanged(playerState->GetCoins());
	}

	if (bGameStateBound && bPlayerStartedBound)
	{
		RefreshScoreboard();
		GetWorldTimerManager().ClearTimer(BindTimerHandle);
	}
}

void AMPHUD::HandleMatchStateChanged(EMPMatchState newState)
{
	RefreshMatchInfo();
}

void AMPHUD::HandleRemainingTimeChanged(int32 newTime)
{
	RefreshMatchInfo();
}

void AMPHUD::HandleCoinsChanged(int32 newCoins)
{
	if (HUDWidget)
	{ HUDWidget->SetCoins(newCoins); }
}

void AMPHUD::RefreshMatchInfo()
{
	AMPGameState* gameState = GetWorld()->GetGameState<AMPGameState>();
	if (!HUDWidget || !gameState) return;

	const int32 time = gameState->GetRemainingTime();
	HUDWidget->SetTimerText(gameState->IsPlaying() ? time : 0);

	switch (gameState->GetMatchState())
	{
	case EMPMatchState::WATING:
		HUDWidget->SetCenterMessage(FText::FromString(TEXT("Other Players wating...")));
		break;
	case EMPMatchState::COUNTDOWN:
		HUDWidget->SetCenterMessage(FText::AsNumber(time));
		break;
	case EMPMatchState::PLAYING:
		HUDWidget->SetCenterMessage(FText::GetEmpty());
	case EMPMatchState::FINISHED:
	{
		FString name;
		int32 winnerCoins = 0;

		for (const AMPPlayerState* winner : gameState->GetWinners())
		{
			if (!winner) continue;
			name += name.IsEmpty() ? winner->GetPlayerName() : TEXT(", ") + winner->GetPlayerName();
			winnerCoins = winner->GetCoins();
		}
		HUDWidget->SetCenterMessage(FText::FromString(FString::Printf(TEXT("winner : %s {%d 코인}"), *name, winnerCoins)));
		break;
	}
	}
}

void AMPHUD::RefreshScoreboard()
{
	AMPGameState* gameState = GetWorld()->GetGameState<AMPGameState>();
	if (!HUDWidget || !gameState) return;

	AMPPlayerState* myPlayerState = GetOwningPlayerController() ? GetOwningPlayerController()->GetPlayerState<AMPPlayerState>() : nullptr;

	FString text;
	int32 rank = 1;

	for (const AMPPlayerState* playerstate : gameState->GetPlayerStateSortedByCoins())
	{
		text += FString::Printf(TEXT("%d. %s  %d%s \n"),
			rank++, *playerstate->GetPlayerName(), playerstate->GetCoins(), myPlayerState == playerstate ? TEXT(" me") : TEXT(" "));
	}

	HUDWidget->SetScoreboard(text);
}
