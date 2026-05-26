#include "SpartaEnemy.h"

ASpartaEnemy::ASpartaEnemy()
{
    PrimaryActorTick.bCanEverTick = true;
}

void ASpartaEnemy::BeginPlay()
{
    Super::BeginPlay();

    CurrentHealth = MaxHealth;
}

void ASpartaEnemy::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
}

float ASpartaEnemy::TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser)
{
    float ActualDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);

    CurrentHealth -= ActualDamage;

    UE_LOG(LogTemp, Warning, TEXT("SpartaEnemy Left Health: %f"), CurrentHealth);

    if (CurrentHealth <= 0.0f)
    {
        Destroy();
    }

    return ActualDamage;
}