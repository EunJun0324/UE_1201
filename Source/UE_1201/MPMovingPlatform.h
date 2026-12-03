#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MPMovingPlatform.generated.h"

UCLASS()
class UE_1201_API AMPMovingPlatform : public AActor
{
	GENERATED_BODY()
	
public:	
	AMPMovingPlatform();

	virtual void Tick(float DeltaTime) override;

protected:
	virtual void BeginPlay() override;

private :
	void TickServerOnly(float deltaSeconds);

protected :
	UPROPERTY(VisibleAnywhere, Category = "Platform")
	TObjectPtr<class UStaticMeshComponent> Mesh;

	UPROPERTY(EidtAnywhere, Category = "Platform", meta = (MakeEditWidget))
	FVector TargetOffset = FVector(0.f, 0.f, 300.f);

	UPROPERTY(EidtAnywhere, Category = "Platform", meta = (ClampMin = "1.0"))
	float Speed = 200.f;

private :
	FVector StartLocation;
	FVector EndLocation;
	bool bMovingToEnd = true;
};
