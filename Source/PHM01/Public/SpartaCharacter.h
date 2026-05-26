#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "InputActionValue.h"
#include "SpartaCharacter.generated.h"

UCLASS()
class PHM01_API ASpartaCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    ASpartaCharacter();

protected:
    virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

    // 함수들 선언
    void Move(const FInputActionValue& value);
    void StartJump(const FInputActionValue& value);
    void StopJump(const FInputActionValue& value);
    void Look(const FInputActionValue& value);
    void StartSprint(const FInputActionValue& value);
    void StopSprint(const FInputActionValue& value);
    void SwitchToRifle(const FInputActionValue& value);
    void SwitchToPistol(const FInputActionValue& value);
    void StartFire(const FInputActionValue& value);
    void StopFire(const FInputActionValue& value);
    void TriggerAutomaticFire();
    void Fire(const FInputActionValue& value);
    void StartAim(const FInputActionValue& value);
    void StopAim(const FInputActionValue& value);
    void StartReload(const FInputActionValue& value);

    // 변수 선언 (재정의 방지를 위해 1회씩만 선언)
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
    class UInputAction* SwitchWeapon1Action;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
    class UInputAction* SwitchWeapon2Action;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
    class UInputAction* AimAction;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
    class UInputAction* ReloadAction;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
    class USpringArmComponent* SpringArmComp;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
    class UCameraComponent* CameraComp;

    float NormalSpeed;
    float SprintSpeedMultiplier;
    float SprintSpeed;
    bool bIsAutomaticWeapon;
    bool bIsAiming;
    int32 MaxAmmo;
    int32 CurrentAmmo;
    FTimerHandle FireTimerHandle;
};