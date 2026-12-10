#include "MP_Coin.h"

AMP_Coin::AMP_Coin()
{
	PrimaryActorTick.bCanEverTick = true;

}

void AMP_Coin::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{}

void AMP_Coin::BeginPlay()
{
	Super::BeginPlay();
	
}

void AMP_Coin::OnRep_IsActive()
{}

void AMP_Coin::OnCoinBeginOverlap(UPrimitiveComponent * overlappedComponent, AActor * otherActor, UPrimitiveComponent * otherComp, int32 otherBodyIndex, bool bFromSweep, const FHitResult & sweepResult)
{}

void AMP_Coin::Multicast_PlayPickupEffect_Implementation()
{}

void AMP_Coin::SetCoinActive(bool bNewActive)
{}



