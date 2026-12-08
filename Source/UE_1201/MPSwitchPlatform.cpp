#include "MPSwitchPlatform.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Gameframework/Character.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Net/UnrealNetwork.h"
#include "TimerManager.h"


AMPSwitchPlatform::AMPSwitchPlatform()
{
	{
		Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
		SetRootComponent(Mesh);

		static ConstructorHelpers::FObjectFinder<UStaticMesh> CYLINDER_MESH(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
		if (CYLINDER_MESH.Succeeded()) { Mesh->SetStaticMesh(CYLINDER_MESH.Object); }
		else { UE_LOG(LogTemp, Warning, TEXT("CYLINDER_MESH is not loaded")); }

		Mesh->SetRelativeScale3D(FVector(1.5f, 1.5f, 0.1f));
	}

	{
		Trigger = CreateDefaultSubobject<UBoxComponent>(TEXT("Trigger"));
		Trigger->SetupAttachment(Mesh);
		Trigger->SetBoxExtent(FVector(50.f, 50.f, 100.f));
		Trigger->SetRelativeLocation(FVector(0.f, 0.f, 150.f));
		Trigger->SetCollisionProfileName(TEXT("Trigger"));
	}

	bReplicates = true;
}

void AMPSwitchPlatform::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AMPSwitchPlatform, bIsOn);
}

void AMPSwitchPlatform::BeginPlay()
{
	Super::BeginPlay();
	
	DynamicMaterial = Mesh->CreateAndSetMaterialInstanceDynamic(0);

	ApplyVisuals();

	if (HasAuthority())
	{ Trigger->OnComponentBeginOverlap.AddDynamic(this, &AMPSwitchPlatform::OnTriggerBeginOverlap); }
}

void AMPSwitchPlatform::OnRep_IsOn()
{
	ApplyVisuals();
}

void AMPSwitchPlatform::OnTriggerBeginOverlap(UPrimitiveComponent * overlappedComponent, AActor * otherActor, UPrimitiveComponent * otherComp, int32 otherBodyIndex, bool bFromSweep, const FHitResult & sweepResult)
{
	if (!Cast<ACharacter>(otherActor)) return;

	SetIsOn(true);

	GetWorldTimerManager().SetTimer(OffTimerHandle, FTimerDelegate::CreateUObject(this, &AMPSwitchPlatform::SetIsOn, false), ActiveDuration, false);
}

void AMPSwitchPlatform::SetIsOn(bool bNewIsOn)
{
	if (!HasAuthority() || bIsOn == bNewIsOn) return;

	bIsOn = bNewIsOn;
	OnRep_IsOn();
}

void AMPSwitchPlatform::ApplyVisuals()
{
	if (DynamicMaterial)
	{
		DynamicMaterial->SetVectorParameterValue(TEXT("Color"), bIsOn ? OnColor : OffColor);
	}

	for (AActor* actor : LinkedActors)
	{
		if (actor)
		{
			actor->SetActorHiddenInGame(!bIsOn);
			actor->SetActorEnableCollision(bIsOn);
		}
	}
}


