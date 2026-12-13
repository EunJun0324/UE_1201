#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "MPCharacter.generated.h"

UCLASS()
class UE_1201_API AMPCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AMPCharacter();
	
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	virtual void NotifyControllerChanged() override;

protected:
	virtual void BeginPlay() override;

protected : // RPC
	UFUNCTION(Server, Reliable)
	void Server_Dash();

	UFUNCTION(NetMulticast, Unreliable)
	void Multicast_PlayDashEffect();

protected :
	void DrawRoleDebug();
	bool CanDash() const;
	void PerformDash();
	void CheckFall();
	bool IsInputLocked() const;

protected :
	void Move(const struct FInputActionValue& Value);
	void Look(const struct FInputActionValue & Value);
	void Dash();
	virtual void Jump() override;

protected : // Camera
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	TObjectPtr<class USpringArmComponent> SpringArm;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	TObjectPtr<class UCameraComponent> Camera;

protected :
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Coin")
	TObjectPtr<class UMPCoinCollectorComponent> CoinCollector;

protected : // Input
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<class UInputMappingContext> DefaultMappingContext;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<class UInputAction> MoveAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<class UInputAction> LookAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<class UInputAction> JumpAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<class UInputAction> DashAction;

protected : // Debug
	UPROPERTY(EditAnywhere, Category = "Debug")
	bool bShowRoleDebug = true;

protected : // Dash
	UPROPERTY(EditDefaultsOnly, Category = "Dash")
	float DashStrength = 1500.f;

	UPROPERTY(EditDefaultsOnly, Category = "Dash")
	float DashCooldown = 1.5f;

	UPROPERTY(EditDefaultsOnly, Category = "Dash")
	TObjectPtr<class USoundCue> DashSound;

	UPROPERTY(EditDefaultsOnly, Category = "Respawn")
	float FallZ = -1000.f;

private :
	float LastDashTime = -100.f;
	bool bHasFallen = false;

public :
	FORCEINLINE UMPCoinCollectorComponent* GetColinCollector() const { return CoinCollector; }
};
