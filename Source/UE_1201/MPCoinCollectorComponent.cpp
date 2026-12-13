#include "MPCoinCollectorComponent.h"
#include "MP_Coin.h"
#include "MPPlayerState.h"
#include "MPHUD.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "Net/UnrealNetwork.h"
#include "TimerManager.h"

UMPCoinCollectorComponent::UMPCoinCollectorComponent()
{
	PrimaryComponentTick.bCanEverTick = false;

	SetIsReplicatedByDefault(true);
}

void UMPCoinCollectorComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME_CONDITION(UMPCoinCollectorComponent, Streak, COND_OwnerOnly);
}

void UMPCoinCollectorComponent::CollectCoin(AMP_Coin* coin)
{
	AActor* owner = GetOwner();

	if (!coin || !owner || !owner->HasAuthority()) return;

	const APawn* pawn = Cast<APawn>(owner);
	AMPPlayerState* playerState = pawn ? pawn->GetPlayerState<AMPPlayerState>() : nullptr;
	if (!playerState) return;

	Streak++;
	OnRep_Streak();

	int32 amount = coin->GetCoinValue();
	if (StreakBonusEvery > 0 && Streak % StreakBonusEvery == 0)
	{ amount += 1; }

	playerState->AddCoins(amount);

	Client_OnCoinCollected(amount);

	GetWorld()->GetTimerManager().SetTimer(StreakResetTimerHandle, this,
		&UMPCoinCollectorComponent::OnRep_Streak, StreakWindow, false);
}

AMPHUD* UMPCoinCollectorComponent::GetLocalHUD() const
{
	if (!IsOwnerLocallyControllered()) return nullptr;

	const APawn* pawn = Cast<APawn>(GetOwner());
	const APlayerController* playerController = pawn->GetController<APlayerController>();

	return playerController ? playerController->GetHUD<AMPHUD>() : nullptr;
}

void UMPCoinCollectorComponent::OnRep_Streak()
{
	if (!IsOwnerLocallyControllered()) return;

	if (AMPHUD* hud = GetLocalHUD())
	{ hud->SetStreak(Streak); }
}

void UMPCoinCollectorComponent::Client_OnCoinCollected_Implementation(int32 amount)
{
	if (AMPHUD* hud = GetLocalHUD())
	{ hud->ShowCoinPopup(amount); }
}

void UMPCoinCollectorComponent::ResetStreak()
{
	Streak = 0;
	OnRep_Streak();
}

bool UMPCoinCollectorComponent::IsOwnerLocallyControllered() const
{
	const APawn* pawn = Cast<APawn>(GetOwner());
	return pawn && pawn->IsLocallyControlled();
}


