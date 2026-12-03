#include "MPGameMode.h"
#include "MPLogHelpers.h"
#include "MPCharacter.h"
#include "MPGameState.h"
#include "MPHUD.h"
#include "MPPlayerController.h"
#include "MPPlayerState.h"
#include "TimerManager.h"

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
}

void AMPGameMode::BeginPlay()
{
	Super::BeginPlay();

	MP_LOG(TEXT("BeginPlay	(GameMode는 서버에만 존재합니다.)"));
}
