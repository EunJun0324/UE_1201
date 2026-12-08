#include "MPFallingPlatform.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/Character.h"
#include "Net/UnrealNetwork.h"
#include "TimerManager.h"

AMPFallingPlatform::AMPFallingPlatform()
{
	PrimaryActorTick.bCanEverTick = true;

}

void AMPFallingPlatform::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// 쉐이크
}

void AMPFallingPlatform::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{}

void AMPFallingPlatform::BeginPlay()
{
	Super::BeginPlay();
	
}

void AMPFallingPlatform::OnRep_State()
{}

void AMPFallingPlatform::OnTriggerBeginOverlap(UPrimitiveComponent * overlappedComponent, AActor * otherActor, UPrimitiveComponent * otherComp, int32 otherBodyIndex, bool bFromSweep, const FHitResult & sweepResult)
{}

void AMPFallingPlatform::SetState(EFallingPlatformState newState)
{}


