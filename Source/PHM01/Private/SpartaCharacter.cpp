#include "SpartaCharacter.h"
#include "GameFramework/SpringArmComponent.h"
#include "SpartaPlayerController.h"
#include "EnhancedInputComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "DrawDebugHelpers.h"


ASpartaCharacter::ASpartaCharacter()
{
	PrimaryActorTick.bCanEverTick = false;

	// 1. 스프링암 설정
	SpringArmComp = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArmComp->SetupAttachment(RootComponent);
	SpringArmComp->TargetArmLength = 0.0f;
	SpringArmComp->bUsePawnControlRotation = true;

	// 2. 카메라 설정
	CameraComp = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	CameraComp->SetupAttachment(SpringArmComp, USpringArmComponent::SocketName);
	CameraComp->SetRelativeLocation(FVector(25.0f, 0.0f, 70.0f));
	CameraComp->bUsePawnControlRotation = false;

	// 3. 캐릭터 회전 설정
	bUseControllerRotationYaw = true;
	bUseControllerRotationPitch = false;
	bUseControllerRotationRoll = false;

	// 4. 이동 및 속도 설정
	NormalSpeed = 600.0f;
	SprintSpeedMultiplier = 1.7f;
	SprintSpeed = NormalSpeed * SprintSpeedMultiplier;

	GetCharacterMovement()->MaxWalkSpeed = NormalSpeed;
	GetCharacterMovement()->bOrientRotationToMovement = false;
}

void ASpartaCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(PlayerInputComponent))
	{
		if (ASpartaPlayerController* PlayerController = CastChecked<ASpartaPlayerController>(GetController()))
		{
			if (PlayerController->MoveAction) EnhancedInputComponent->BindAction(PlayerController->MoveAction, ETriggerEvent::Triggered, this, &ASpartaCharacter::Move);
			if (PlayerController->JumpAction)
			{
				EnhancedInputComponent->BindAction(PlayerController->JumpAction, ETriggerEvent::Triggered, this, &ASpartaCharacter::StartJump);
				EnhancedInputComponent->BindAction(PlayerController->JumpAction, ETriggerEvent::Completed, this, &ASpartaCharacter::StopJump);
			}
			if (PlayerController->LookAction) EnhancedInputComponent->BindAction(PlayerController->LookAction, ETriggerEvent::Triggered, this, &ASpartaCharacter::Look);
			if (PlayerController->SprintAction)
			{
				EnhancedInputComponent->BindAction(PlayerController->SprintAction, ETriggerEvent::Triggered, this, &ASpartaCharacter::StartSprint);
				EnhancedInputComponent->BindAction(PlayerController->SprintAction, ETriggerEvent::Completed, this, &ASpartaCharacter::StopSprint);
			}
			if (SwitchWeapon1Action) EnhancedInputComponent->BindAction(SwitchWeapon1Action, ETriggerEvent::Started, this, &ASpartaCharacter::SwitchToRifle);
			if (SwitchWeapon2Action) EnhancedInputComponent->BindAction(SwitchWeapon2Action, ETriggerEvent::Started, this, &ASpartaCharacter::SwitchToPistol);
			if (PlayerController->FireAction)
			{
				EnhancedInputComponent->BindAction(PlayerController->FireAction, ETriggerEvent::Started, this, &ASpartaCharacter::StartFire);
				EnhancedInputComponent->BindAction(PlayerController->FireAction, ETriggerEvent::Completed, this, &ASpartaCharacter::StopFire);
			}
			if (AimAction)
			{
				EnhancedInputComponent->BindAction(AimAction, ETriggerEvent::Started, this, &ASpartaCharacter::StartAim);
				EnhancedInputComponent->BindAction(AimAction, ETriggerEvent::Completed, this, &ASpartaCharacter::StopAim);
			}
			if (ReloadAction) EnhancedInputComponent->BindAction(ReloadAction, ETriggerEvent::Started, this, &ASpartaCharacter::StartReload);
		}
	}
}

void ASpartaCharacter::Move(const FInputActionValue& value)
{
	if (!Controller) return;
	const FVector2D MoveInput = value.Get<FVector2D>();
	if (!FMath::IsNearlyZero(MoveInput.X)) AddMovementInput(GetActorForwardVector(), MoveInput.X);
	if (!FMath::IsNearlyZero(MoveInput.Y)) AddMovementInput(GetActorRightVector(), MoveInput.Y);
}

void ASpartaCharacter::StartJump(const FInputActionValue& value) { Jump(); }
void ASpartaCharacter::StopJump(const FInputActionValue& value) { StopJumping(); }

void ASpartaCharacter::Look(const FInputActionValue& value)
{
	FVector2D LookInput = value.Get<FVector2D>();
	AddControllerYawInput(LookInput.X);
	AddControllerPitchInput(LookInput.Y);
}

void ASpartaCharacter::StartSprint(const FInputActionValue& value) { if (GetCharacterMovement()) GetCharacterMovement()->MaxWalkSpeed = SprintSpeed; }
void ASpartaCharacter::StopSprint(const FInputActionValue& value) { if (GetCharacterMovement()) GetCharacterMovement()->MaxWalkSpeed = NormalSpeed; }

// 임시 무기 전환 (나중에 진짜 총을 바꾸도록 고칠 예정)
void ASpartaCharacter::SwitchToRifle(const FInputActionValue& value) { StopFire(value); UE_LOG(LogTemp, Warning, TEXT("1번 소총 선택 (원상복구 상태)")); }
void ASpartaCharacter::SwitchToPistol(const FInputActionValue& value) { StopFire(value); UE_LOG(LogTemp, Warning, TEXT("2번 권총 선택 (원상복구 상태)")); }

void ASpartaCharacter::StartFire(const FInputActionValue& value)
{
	Fire(value);
	// 임시로 일단 소총처럼 연사가 돌게 해둡니다.
	GetWorldTimerManager().SetTimer(FireTimerHandle, this, &ASpartaCharacter::TriggerAutomaticFire, 0.15f, true);
}

void ASpartaCharacter::StopFire(const FInputActionValue& value) { GetWorldTimerManager().ClearTimer(FireTimerHandle); }
void ASpartaCharacter::TriggerAutomaticFire() { FInputActionValue DummyValue; Fire(DummyValue); }

// 순수 발사 로직
void ASpartaCharacter::Fire(const FInputActionValue& value)
{
	if (!Controller) return;

	if (bIsAiming == false)
	{
		UE_LOG(LogTemp, Warning, TEXT("조준하지 않아 발사가 차단되었습니다."));
		StopFire(value);
		return;
	}

	// --- 순수 라인트레이스만 실행 ---
	FVector CameraLocation = CameraComp->GetComponentLocation();
	FRotator CameraRotation = CameraComp->GetComponentRotation();
	FVector TraceEnd = CameraLocation + (CameraRotation.Vector() * 5000.0f);

	FHitResult HitResult;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);

	bool bHit = GetWorld()->LineTraceSingleByChannel(HitResult, CameraLocation, TraceEnd, ECC_Visibility, Params);
	DrawDebugLine(GetWorld(), CameraLocation, TraceEnd, FColor::Red, false, 0.5f);

	if (bHit && HitResult.GetActor())
	{
		UGameplayStatics::ApplyDamage(HitResult.GetActor(), 20.0f, GetController(), this, UDamageType::StaticClass());
	}
	UE_LOG(LogTemp, Log, TEXT("무기가 없습니다!!"));
}

// 조준 시스템은 완벽하니 유지
void ASpartaCharacter::StartAim(const FInputActionValue& value) { bIsAiming = true; if (CameraComp) CameraComp->SetFieldOfView(60.0f); }
void ASpartaCharacter::StopAim(const FInputActionValue& value) { bIsAiming = false; if (CameraComp) CameraComp->SetFieldOfView(90.0f); }

// 임시 장전
void ASpartaCharacter::StartReload(const FInputActionValue& value) { UE_LOG(LogTemp, Warning, TEXT("장전 키 입력됨 (원상복구 상태)")); }