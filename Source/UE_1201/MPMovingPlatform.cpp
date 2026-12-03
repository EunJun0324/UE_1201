#include "MPMovingPlatform.h"

AMPMovingPlatform::AMPMovingPlatform()
{
	PrimaryActorTick.bCanEverTick = true;

}

void AMPMovingPlatform::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AMPMovingPlatform::BeginPlay()
{
	Super::BeginPlay();
	
}

void AMPMovingPlatform::TickServerOnly(float deltaSeconds)
{}


