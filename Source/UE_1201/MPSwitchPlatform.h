#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MPSwitchPlatform.generated.h"


// 밟는다면 LinkedActors 가 5초간 나타나는 플랫폼
UCLASS()
class UE_1201_API AMPSwitchPlatform : public AActor
{
	GENERATED_BODY()
	
public:	
	AMPSwitchPlatform();

	virtual void Tick(float DeltaTime) override;
protected:
	virtual void BeginPlay() override;

protected :
	UPROPERTY(VisibleAnywhere, Category = "Switch")
	TObjectPtr<class UStaticMeshComponent> Mesh;

	UPROPERTY(VisibleAnywhere, Category = "Switch")
	TObjectPtr<class UBoxComponent> Trigger;

	UPROPERTY(EditInstanceOnly, Category = "Switch")
	TArray<TObjectPtr<AActor>> LinkedActors;

	UPROPERTY(EditAnywhere, Category = "Switch")
	float ActiveDuration = 5.f;

};
