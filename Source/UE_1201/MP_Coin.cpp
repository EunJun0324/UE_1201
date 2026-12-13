#include "MP_Coin.h"
#include "MPLogHelpers.h"
#include "MPCoinCollectorComponent.h"
#include "MPGameState.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/RotatingMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Net/UnrealNetwork.h"
#include "Sound/SoundCue.h"
#include "TimerManager.h"

AMP_Coin::AMP_Coin()
{
	{
		Collision = CreateDefaultSubobject<USphereComponent>(TEXT("Collision"));
		Collision->InitSphereRadius(50.f);
		Collision->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
		SetRootComponent(Collision);
	}

	{
		Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
		Mesh->SetupAttachment(Collision);
		Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

		static ConstructorHelpers::FObjectFinder<UStaticMesh> CYLINDER_MESH(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
		if (CYLINDER_MESH.Succeeded()) { Mesh->SetStaticMesh(CYLINDER_MESH.Object); }
		else { UE_LOG(LogTemp, Warning, TEXT("CYLINDER_MESH is not loaded")); }

		Mesh->SetRelativeRotation(FRotator(90.f, 0.f, 0.f));
		Mesh->SetRelativeScale3D(FVector(0.6f, 0.6f, 0.1f));
	}

	{
		Rotator = CreateDefaultSubobject<URotatingMovementComponent>(TEXT("Rotator"));
		Rotator->RotationRate = FRotator(0.f, 180.f, 0.f);
	}

	bReplicates = true;
}

void AMP_Coin::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AMP_Coin, bIsActive);
}

void AMP_Coin::BeginPlay()
{
	Super::BeginPlay();
	
	if (UMaterialInstanceDynamic* dynamicMaterial = Mesh->CreateAndSetMaterialInstanceDynamic(0))
	{
		dynamicMaterial->SetVectorParameterValue(TEXT("Color"), CoinColor);
	}

	Collision->OnComponentBeginOverlap.AddDynamic(this, &AMP_Coin::OnCoinBeginOverlap);
}

void AMP_Coin::ResetCoin()
{
	GetWorldTimerManager().ClearTimer(RespawnTimerHandle);
	SetCoinActive(true);
}

void AMP_Coin::OnRep_IsActive()
{
	Mesh->SetVisibility(bIsActive);
	Collision->SetCollisionEnabled(bIsActive ? ECollisionEnabled::QueryOnly : ECollisionEnabled::NoCollision);
}

void AMP_Coin::OnCoinBeginOverlap(UPrimitiveComponent * overlappedComponent, AActor * otherActor, UPrimitiveComponent * otherComp, int32 otherBodyIndex, bool bFromSweep, const FHitResult & sweepResult)
{
	if (!HasAuthority() && !bIsActive) return;

	const AMPGameState* gameState = GetWorld()->GetGameState<AMPGameState>();
	if (!gameState || !gameState->IsPlaying()) return;

	UMPCoinCollectorComponent* collector = otherActor->FindComponentByClass<UMPCoinCollectorComponent>();
	if (!collector) return;

	SetCoinActive(false);

	collector->CollectCoin(this);

	Multicast_PlayPickupEffect();

	if (RespawnDelay > 0.f)
	{
		GetWorldTimerManager().SetTimer(RespawnTimerHandle,
			FTimerDelegate::CreateUObject(this, &AMP_Coin::SetCoinActive, true), RespawnDelay, false);
	}
}

void AMP_Coin::Multicast_PlayPickupEffect_Implementation()
{
	if (PickupSound)
	{ UGameplayStatics::PlaySoundAtLocation(this, PickupSound, GetActorLocation()); }
}

void AMP_Coin::SetCoinActive(bool bNewActive)
{
	if (!HasAuthority()) return;

	bIsActive = bNewActive;
	OnRep_IsActive();
}



