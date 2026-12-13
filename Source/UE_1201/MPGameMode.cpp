#include "MPGameMode.h"
#include "MPLogHelpers.h"
#include "MP_Coin.h"
#include "MPCharacter.h"
#include "MPGameState.h"
#include "MPHUD.h"
#include "MPPlayerController.h"
#include "MPPlayerState.h"
#include "TimerManager.h"
#include "EngineUtils.h"

AMPGameMode::AMPGameMode()
{
	DefaultPawnClass      =        AMPCharacter::StaticClass();
	PlayerControllerClass = AMPPlayerController::StaticClass();
	PlayerStateClass      =      AMPPlayerState::StaticClass();
	GameStateClass        =        AMPGameState::StaticClass();
	HUDClass              =              AMPHUD::StaticClass();
}

void AMPGameMode::PostLogin(APlayerController * newPlayer)
{
	Super::PostLogin(newPlayer);

	MP_LOG(TEXT("PostLogin:	%s	(현재 인원 %d)"), *GetNameSafe(newPlayer), GetNumPlayers());

	if (AMPPlayerController* playerController = Cast<AMPPlayerController>(newPlayer))
	{
		const AMPGameState* gameState = GetGameState<AMPGameState>();
		const bool bLocked = gameState && 
			(gameState->GetMatchState() == EMPMatchState::COUNTDOWN || gameState->GetMatchState() == EMPMatchState::FINISHED);

		playerController->Client_SetInputLocked(bLocked);
	}

	TryStartCountDown();
}

void AMPGameMode::BeginPlay()
{
	Super::BeginPlay();

	MP_LOG(TEXT("BeginPlay	(GameMode는 서버에만 존재합니다.)"));
}

void AMPGameMode::HandlePlayerFell(AMPCharacter* fallenCharacter)
{
	if (!fallenCharacter) return;

	AController* controller = fallenCharacter->GetController();
	MP_LOG(TEXT("%s 낙사!"), *GetNameSafe(fallenCharacter));

	AMPGameState* gameState = GetGameState<AMPGameState>();
	if (!gameState || gameState->GetMatchState() != EMPMatchState::PLAYING) return;

	if (AMPPlayerState* playerState = fallenCharacter->GetPlayerState<AMPPlayerState>())
	{ playerState->AddCoins(-FallPenalty); }

	fallenCharacter->Destroy();
	if (!controller) return;

	TWeakObjectPtr<AController> weakController = controller;
	FTimerHandle respawnHandle;
	GetWorldTimerManager().SetTimer(respawnHandle, FTimerDelegate::CreateWeakLambda(this, [this, weakController]()
		{
			AController* c = weakController.Get();
			if (c && !c->GetPawn()) { RestartPlayer(c); }
		}), RespawnDelay, false);
}

void AMPGameMode::TryStartCountDown()
{
	AMPGameState* gameState = GetGameState<AMPGameState>();
	if (!gameState || gameState->GetMatchState() != EMPMatchState::WATING) return;
	if (GetNumPlayers() < MinPlayerToStart) return;

	StartCountDown();
}

void AMPGameMode::StartCountDown()
{
	AMPGameState* gameState = GetGameState<AMPGameState>();

	gameState->SetMatchState(EMPMatchState::COUNTDOWN);
	gameState->SetRemainingTime(CountDownSeconds);

	SetInputLockedForAll(true);

	GetWorldTimerManager().SetTimer(MatchTimerHandle, this, &AMPGameMode::OnMatchTimerTick, 1.f, true);
}

void AMPGameMode::StartMatch()
{
	AMPGameState* gameState = GetGameState<AMPGameState>();
	gameState->SetMatchState(EMPMatchState::PLAYING);
	gameState->SetRemainingTime(MatchSeconds);
	
	SetInputLockedForAll(false);
}

void AMPGameMode::OnMatchTimerTick()
{
	AMPGameState* gameState = GetGameState<AMPGameState>();
	if (!gameState) return;

	const int32 newTime = gameState->GetRemainingTime() - 1;
	gameState->SetRemainingTime(FMath::Max(0, newTime));

	if (newTime > 0) return;

	switch (gameState->GetMatchState())
	{
	case EMPMatchState::COUNTDOWN: 
	{ 
		StartMatch(); 
		return; 
	}
	case EMPMatchState::PLAYING:
	{
		EndMatch();
		return;
	}
	default: return;
	}
}

void AMPGameMode::EndMatch()
{
	GetWorldTimerManager().ClearTimer(MatchTimerHandle);

	AMPGameState* gameState = GetGameState<AMPGameState>();

	const TArray<AMPPlayerState*> sorted = gameState->GetPlayerStateSortedByCoins();
	TArray<AMPPlayerState*> winners;

	for (AMPPlayerState* playerState : sorted)
	{
		if (playerState->GetCoins() == sorted[0]->GetCoins())
		{ winners.Add(playerState); }
	}

	gameState->SetWinners(winners);

	SetInputLockedForAll(true);

	GetWorldTimerManager().SetTimer(MatchTimerHandle, this, &AMPGameMode::ResetMatch, ResultSeconds, true);

	gameState->SetMatchState(EMPMatchState::FINISHED);
}

void AMPGameMode::ResetMatch()
{
	AMPGameState* gameState = GetGameState<AMPGameState>();
	gameState->SetWinners({});

	for (APlayerState* playerState : gameState->PlayerArray)
	{
		if (AMPPlayerState* mpPlayerState = Cast<AMPPlayerState>(playerState))
		{
			mpPlayerState->ResetCoins();
		}
	}

	for (TActorIterator<AMP_Coin> iter(GetWorld()); iter; ++iter)
	{
		iter->ResetCoin();
	}

	for (FConstPlayerControllerIterator iter = GetWorld()->GetPlayerControllerIterator(); iter; ++iter)
	{
		APlayerController* playerController = iter->Get();
		if (!playerController) return;

		if (APawn* oldPawn = playerController->GetPawn())
		{ oldPawn->Destroy(); }

		RestartPlayer(playerController);
	}

	gameState->SetMatchState(EMPMatchState::WATING);
	TryStartCountDown();
}

void AMPGameMode::SetInputLockedForAll(bool bLocked)
{
	for (FConstPlayerControllerIterator iter = GetWorld()->GetPlayerControllerIterator(); iter; ++iter)
	{
		if (AMPPlayerController* playerController = Cast<AMPPlayerController>(iter->Get()))
		{ playerController->Client_SetInputLocked(bLocked); }
	}
}
