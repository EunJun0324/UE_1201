#include "MPCharacter.h"
#include "MPLogHelpers.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "DrawDebugHelpers.h"

AMPCharacter::AMPCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.f);

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw   = false;
	bUseControllerRotationRoll  = false;

	{
		UCharacterMovementComponent* movement = GetCharacterMovement();
		movement->bOrientRotationToMovement = true;
		movement->RotationRate = FRotator(0.f, 500.f, 0.f);
		movement->JumpZVelocity = 700.f;
		movement->AirControl = 0.35f;
		movement->MaxWalkSpeed = 500.f;
		movement->BrakingDecelerationFalling = 1500.f;
	}

	{
		GetMesh()->SetRelativeLocation(FVector(0.f, 0.f, -90.f));
		GetMesh()->SetRelativeRotation(FRotator(0.f, -90.f, 0.f));
	}
	
	{
		SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
		SpringArm->SetupAttachment(RootComponent);
		SpringArm->TargetArmLength = 400.f;
		SpringArm->bUsePawnControlRotation = true;
	}

	{
		Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
		Camera->SetupAttachment(SpringArm, USpringArmComponent::SocketName);
		Camera->bUsePawnControlRotation = false;
	}
}

void AMPCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (bShowRoleDebug)
	{
		DrawRoleDebug();
	}
}

void AMPCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if(UEnhancedInputComponent* eIC = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		eIC->BindAction(JumpAction, ETriggerEvent::Started, this, &AMPCharacter::Jump);
		eIC->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);
		eIC->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AMPCharacter::Move);
		eIC->BindAction(LookAction, ETriggerEvent::Triggered, this, &AMPCharacter::Look);
	}
}

void AMPCharacter::NotifyControllerChanged()
{
	Super::NotifyControllerChanged();

	if (const APlayerController* playerController = Cast<APlayerController>(Controller))
	{
		if (UEnhancedInputLocalPlayerSubsystem* subSystem =
			ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(playerController->GetLocalPlayer()))
		{
			if (DefaultMappingContext)
			{
				subSystem->AddMappingContext(DefaultMappingContext, 0);
			}
		}
	}
}


void AMPCharacter::BeginPlay()
{
	Super::BeginPlay();
	
	MP_LOG(TEXT("BeginPlay	LocalRole=%s	RemoteRole=%s"),
		*UEnum::GetValueAsString(GetLocalRole()), 
		*UEnum::GetValueAsString(GetRemoteRole()))
}

void AMPCharacter::DrawRoleDebug()
{
	const FString text = FString::Printf(TEXT("Local : %s\nRemote : %s"),
		*UEnum::GetValueAsString(GetLocalRole()),
		*UEnum::GetValueAsString(GetRemoteRole()));

	// 내가 조종하는 캐릭터는 초록 아니라면 흰색
	const FColor color = IsLocallyControlled() ? FColor::Green : FColor::White;

	// 액터 기준 상대좌표에서 로그를 그림.
	DrawDebugString(GetWorld(), FVector(0.f, 0.f, 120.f), text, this, color, 0.f, true, 1.2f);
}

void AMPCharacter::Move(const FInputActionValue& Value)
{
	const FVector2D Axis = Value.Get<FVector2D>();
	if (!Controller) return;
	
	const FRotator YawRotation(0.f, Controller->GetControlRotation().Yaw, 0.f);
	const FVector Forward = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	const FVector Right = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);
	
	AddMovementInput(Forward, Axis.Y);
	AddMovementInput(Right, Axis.X);
	   
}

void AMPCharacter::Look(const FInputActionValue & Value)
{
	const FVector2D Axis = Value.Get<FVector2D>();
	AddControllerYawInput(Axis.X);
	AddControllerPitchInput(Axis.Y);

}
      
void AMPCharacter::Jump()
{
	Super::Jump();
}




