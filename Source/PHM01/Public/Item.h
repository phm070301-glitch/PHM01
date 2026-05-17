#pragma once
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Item.generated.h"

UCLASS()
class PHM01_API AItem : public AActor
{
    GENERATED_BODY()

public:
    AItem();

protected:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Item|Components")
    USceneComponent* SceneRoot;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item|Components")
    UStaticMeshComponent* StaticMeshComp;

    // --- 회전 관련 변수 ---
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item|Properties")
    float RotationSpeed;

    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;

    UFUNCTION(BlueprintCallable, Category = "Item|Actions")
    void ResetActorPosition();

    UFUNCTION(BlueprintPure, Category = "Item|Properties")
    float GetRotationSpeed() const;

    UFUNCTION(BlueprintImplementableEvent, Category = "Item|Event")
    void OnItemPickedUP();

    // --- 이동 관련 변수 ---
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item|Properties")
    FVector MoveSpeed; // 1초에 어느 방향으로 얼마나 이동할지 (X, Y, Z)

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item|Properties")
	float MaxDistance; //왕복할 최대 거리

    FVector StartLocation;
};