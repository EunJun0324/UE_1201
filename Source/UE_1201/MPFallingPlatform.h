#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MPFallingPlatform.generated.h"

UENUM()
enum class EFallingPlatformState : uint8
{
	IDLE   ,
	SHAKING,
	FALLEN ,
};

UCLASS()
class UE_1201_API AMPFallingPlatform : public AActor
{
	GENERATED_BODY()
	
public:	
	AMPFallingPlatform();

	virtual void Tick(float DeltaTime) override;

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

protected:
	virtual void BeginPlay() override;

protected:
	UFUNCTION()
	void OnRep_State();

	UFUNCTION()
	void OnTriggerBeginOverlap(UPrimitiveComponent* overlappedComponent, AActor* otherActor, UPrimitiveComponent* otherComp, int32 otherBodyIndex, bool bFromSweep, const FHitResult& sweepResult);

private:
	void SetState(EFallingPlatformState newState);

protected:	
	UPROPERTY(VisibleAnywhere, Category = "Platform")
	TObjectPtr<class USceneComponent> Root;

	UPROPERTY(VisibleAnywhere, Category = "Platform")
	TObjectPtr<class UStaticMeshComponent> Mesh;

	UPROPERTY(VisibleAnywhere, Category = "Platform")
	TObjectPtr<class UBoxComponent> Trigger;

	UPROPERTY(EditAnywhere, Category = "Platform")
	float ShakeTime = 1.f;

	UPROPERTY(EditAnywhere, Category = "Platform")
	float RespawnTime = 3.f;

	float ShakeAmount = 4.f;

	UPROPERTY(ReplicatedUsing = OnRep_State)
	EFallingPlatformState State = EFallingPlatformState::IDLE;

private :
	FTimerHandle StateTimeHandle;
	FVector      MeshBaseLocation;
};
