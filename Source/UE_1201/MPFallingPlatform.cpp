#include "MPFallingPlatform.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/Character.h"
#include "Net/UnrealNetwork.h"
#include "TimerManager.h"

AMPFallingPlatform::AMPFallingPlatform()
{
	PrimaryActorTick.bCanEverTick = true;

	{
		Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
		SetRootComponent(Root);
	}

	{
		Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
		Mesh->SetupAttachment(Root);

		static ConstructorHelpers::FObjectFinder<UStaticMesh> CUBE_MESH(TEXT("/Engine/BasicShapes/Cube.Cube"));
		if (CUBE_MESH.Succeeded()) { Mesh->SetStaticMesh(CUBE_MESH.Object); }
		else { UE_LOG(LogTemp, Warning, TEXT("CUBE_MESH is not loaded")); }

		Mesh->SetRelativeScale3D(FVector(2.f, 2.f, 0.3f));
	}

	{
		Trigger = CreateDefaultSubobject<UBoxComponent>(TEXT("Trigger"));
		Trigger->SetupAttachment(Root);
		Trigger->SetBoxExtent(FVector(95.f, 95.f, 20.f));
		Trigger->SetRelativeLocation(FVector(0.f, 0.f, 30.f));
		Trigger->SetCollisionProfileName(TEXT("Trigger"));
	}

	bReplicates = true;
}

void AMPFallingPlatform::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (State == EFallingPlatformState::SHAKING)
	{
		Mesh->SetRelativeLocation(MeshBaseLocation + FMath::VRand() * ShakeAmount);
	}
}

void AMPFallingPlatform::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AMPFallingPlatform, State);
}

void AMPFallingPlatform::BeginPlay()
{
	Super::BeginPlay();
	
	MeshBaseLocation = Mesh->GetRelativeLocation();

	if (HasAuthority())
	{ Trigger->OnComponentBeginOverlap.AddDynamic(this, &AMPFallingPlatform::OnTriggerBeginOverlap); }
}

void AMPFallingPlatform::OnRep_State()
{
	const bool bSolid = (State != EFallingPlatformState::FALLEN);

	Mesh->SetVisibility(bSolid);
	Mesh->SetCollisionEnabled(bSolid ? ECollisionEnabled::QueryAndPhysics : ECollisionEnabled::NoCollision);

	if (State != EFallingPlatformState::SHAKING)
	{
		Mesh->SetRelativeLocation(MeshBaseLocation);
	}
}

void AMPFallingPlatform::OnTriggerBeginOverlap(UPrimitiveComponent * overlappedComponent, AActor * otherActor, UPrimitiveComponent * otherComp, int32 otherBodyIndex, bool bFromSweep, const FHitResult & sweepResult)
{
	if (State == EFallingPlatformState::IDLE && Cast<ACharacter>(otherActor))
	{ SetState(EFallingPlatformState::SHAKING); }
}

void AMPFallingPlatform::SetState(EFallingPlatformState newState)
{
	if (!HasAuthority()) return;

	State = newState;
	OnRep_State(); 

	if (State == EFallingPlatformState::SHAKING)
	{
		GetWorldTimerManager().SetTimer(StateTimeHandle, 
			FTimerDelegate::CreateUObject(this, &AMPFallingPlatform::SetState, EFallingPlatformState::FALLEN), ShakeTime, false);
	}
	else if (State == EFallingPlatformState::FALLEN)
	{
		GetWorldTimerManager().SetTimer(StateTimeHandle,
			FTimerDelegate::CreateUObject(this, &AMPFallingPlatform::SetState, EFallingPlatformState::IDLE), RespawnTime, false);
	}
}


