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

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

protected:
	virtual void BeginPlay() override;

protected:
	UFUNCTION()
	void OnRep_IsOn();

	UFUNCTION()
	void OnTriggerBeginOverlap(UPrimitiveComponent* overlappedComponent, AActor* otherActor, UPrimitiveComponent* otherComp, int32 otherBodyIndex, bool bFromSweep, const FHitResult& sweepResult);

private :
	void SetIsOn(bool bNewIsOn);
	void ApplyVisuals();

protected :
	UPROPERTY(VisibleAnywhere, Category = "Switch")
	TObjectPtr<class UStaticMeshComponent> Mesh;

	UPROPERTY(VisibleAnywhere, Category = "Switch")
	TObjectPtr<class UBoxComponent> Trigger;

	UPROPERTY(EditInstanceOnly, Category = "Switch")
	TArray<TObjectPtr<AActor>> LinkedActors;

	UPROPERTY(EditAnywhere, Category = "Switch")
	float ActiveDuration = 5.f;

	UPROPERTY(EditAnywhere, Category = "Switch")
	FLinearColor OffColor = FLinearColor::Black;

	UPROPERTY(EditAnywhere, Category = "Switch")
	FLinearColor OnColor = FLinearColor::Green;

	UPROPERTY(ReplicatedUsing = OnRep_IsOn)
	bool bIsOn = false;

private :
	struct FTimerHandle OffTimerHandle;

	UPROPERTY()
	TObjectPtr<class UMaterialInstanceDynamic> DynamicMaterial;
};
