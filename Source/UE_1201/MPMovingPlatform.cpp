#include "MPMovingPlatform.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/GameStateBase.h"

AMPMovingPlatform::AMPMovingPlatform()
{
	PrimaryActorTick.bCanEverTick = true;

	USceneComponent* root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(root);

	{
		Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
		Mesh->SetupAttachment(root);

		{
			static ConstructorHelpers::FObjectFinder<UStaticMesh> CUBE_MESH(TEXT("/Engine/BasicShapes/Cube.Cube"));
			if (CUBE_MESH.Succeeded()) { Mesh->SetStaticMesh(CUBE_MESH.Object); }
			else { UE_LOG(LogTemp, Warning, TEXT("CUBE_MESH is not loaded")); }
		}

		Mesh->SetRelativeScale3D(FVector(3.f, 3.f, 0.3f));
	}

	bReplicates = true;

	if (HasAuthority())
	{
		SetReplicateMovement(!bUseServerTimeSync);
	}
}

void AMPMovingPlatform::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (bUseServerTimeSync)
	{
		TickServerTimeSync();
	}
	else
	{
		TickServerOnly(DeltaTime);
	}
}

void AMPMovingPlatform::BeginPlay()
{
	Super::BeginPlay();
	
	StartLocation = GetActorLocation();
	EndLocation   = GetActorTransform().TransformPosition(TargetOffset);
}


void AMPMovingPlatform::TickServerOnly(float deltaSeconds)
{
	if (!HasAuthority()) return;

	const FVector goal = bMovingToEnd ? EndLocation : StartLocation;
	const FVector newLocation = FMath::VInterpConstantTo(GetActorLocation(), goal, deltaSeconds, Speed);
	SetActorLocation(newLocation);

	if (newLocation.Equals(goal, 1.f))
	{
		bMovingToEnd = !bMovingToEnd;
	}
}

void AMPMovingPlatform::TickServerTimeSync()
{
	const AGameStateBase* gameState = GetWorld()->GetGameState();
	if (!gameState) return;

	const double distance = FVector::Dist(StartLocation, EndLocation);
	if (distance < KINDA_SMALL_NUMBER) return;

	const double oneWayTime = distance / Speed;
	const double serverTime = gameState->GetServerWorldTimeSeconds(); // 모든 클라이언트에 거의 비슷한 값.

	const double phase = FMath::Fmod(serverTime, oneWayTime * 2.0) / oneWayTime;
	const double alpha = phase <= 1.0f ? phase : 2.0 - phase;

	SetActorLocation(FMath::Lerp(StartLocation, EndLocation, FMath::SmoothStep(0.0, 1.0, alpha)));
}
