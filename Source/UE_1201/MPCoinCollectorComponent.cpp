#include "MPCoinCollectorComponent.h"
#include "MP_Coin.h"
#include "MPPlayerState.h"
#include "GameFramework/Pawn.h"
#include "Net/UnrealNetwork.h"
#include "TimerManager.h"
#include "Kismet/KismetSystemLibrary.h"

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

void UMPCoinCollectorComponent::OnRep_Streak()
{
	if (!IsOwnerLocallyControllered()) return;

	if (Streak >= 2)
	{ UKismetSystemLibrary::PrintString(this, FString::Printf(TEXT("%d 연속!"), Streak), true, true, FLinearColor(1.0f, 0.5f, 0.f), 1.f); }
}

void UMPCoinCollectorComponent::Client_OnCoinCollected_Implementation(int32 amount)
{
	UKismetSystemLibrary::PrintString(this, FString::Printf(TEXT("+%d 코인"), amount), true, true, FLinearColor::Yellow, 1.f);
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


