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

public :
	void HandlePlayerFell(class AMPCharacter* fallenCharacter);

private :
	void TryStartCountDown();
	void StartCountDown();
	void StartMatch();
	void OnMatchTimerTick();
	void EndMatch();
	void ResetMatch();
	void SetInputLockedForAll(bool bLocked);

protected :
	UPROPERTY(EditDefaultsOnly, Category = "Match")
	int32 MinPlayerToStart = 2;

	UPROPERTY(EditDefaultsOnly, Category = "Match")
	int32 CountDownSeconds = 3;

	UPROPERTY(EditDefaultsOnly, Category = "Match")
	int32 MatchSeconds = 60;

	UPROPERTY(EditDefaultsOnly, Category = "Match")
	int32 ResultSeconds = 8;

	UPROPERTY(EditDefaultsOnly, Category = "Respawn")
	float RespawnDelay = 1.5f;

	UPROPERTY(EditDefaultsOnly, Category = "Respawn")
	int32 FallPenalty = 3;

private :
	struct FTimerHandle MatchTimerHandle;
};
