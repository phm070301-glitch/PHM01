#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "SpartaEnemy.generated.h"

UCLASS()
class PHM01_API ASpartaEnemy : public ACharacter
{
    GENERATED_BODY()

public:
    ASpartaEnemy();

protected:
    virtual void BeginPlay() override;

public:
    virtual void Tick(float DeltaTime) override;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Status")
    float MaxHealth = 100.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Status")
    float CurrentHealth;

    virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser) override;
};