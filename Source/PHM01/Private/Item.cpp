#include "Item.h"

AItem::AItem()
{
	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot);

	StaticMeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMeshComp->SetupAttachment(SceneRoot);
	// Script / Engine.StaticMesh''/Game/Resources/Props/SM_Chair.SM_Chair
	static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("/Game/Resources/Props/SM_Star_B.SM_Star_B"));
	if (MeshAsset.Succeeded())
	{
		StaticMeshComp->SetStaticMesh(MeshAsset.Object);
	}

	static ConstructorHelpers::FObjectFinder<UMaterial> MaterialAsset(TEXT("/Game/Resources/Materials/M_Metal_Gold.M_Metal_Gold"));
	if (MaterialAsset.Succeeded())
	{
		StaticMeshComp->SetMaterial(0, MaterialAsset.Object);
	}

	PrimaryActorTick.bCanEverTick = true;
	//회전속도
	RotationSpeed = 90.0f; // 1초당 회전하는 속도

	//이동
	MoveSpeed = FVector(100.0f, 0.0f, 0.0f); // X,Y,Z순으로 1초당 이동하는 속도
	MaxDistance = 300.0f; // 300만큼 갔다가 돌아오도록 설정
}

void AItem::BeginPlay()
{
	Super::BeginPlay();

	OnItemPickedUP();

	// SetActorFVector는 X,Y,Z축 입니다.
	SetActorLocation(FVector(300.0f, 200.0f, 100.0f));
	// SetActorFrotator는 각도입니다.
	SetActorRotation(FRotator(0.0f, 0.0f, 0.0f));
	//SetActorScale3D는 사물의 크기 2.0f면 두배 사이즈 입니다.
	SetActorScale3D(FVector(2.0f));

	//이동
	StartLocation = GetActorLocation();
}

void AItem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!FMath::IsNearlyZero(RotationSpeed))
	{
		//회전
		// RotationSpeed 앞에 '-' 부호를 붙여서 방향을 반대로 바꿉니다.
		// 정자세로 덤블링(앞/뒤)을 할 때 쓰는 축입니다.
		// AddActorLocalRotation(FRotator(-RotationSpeed * DeltaTime, 0.0f, 0.0f));

		// 제자리에서 좌우로 도는 회전입니다.
		AddActorLocalRotation(FRotator(0.0f, -RotationSpeed * DeltaTime, 0.0f));

		// 드릴처럼 회전합니다.
		// AddActorLocalRotation(FRotator(0.0f, 0.0f, -RotationSpeed * DeltaTime));
	}
		// 이동관련
		FVector CurrentLocation = GetActorLocation();
		CurrentLocation += (MoveSpeed * DeltaTime);

		SetActorLocation(CurrentLocation);

		float DistanceMoved = FVector::Dist(StartLocation, CurrentLocation);

		if (DistanceMoved >= MaxDistance)
		{
			// 이동 방향을 정반대로 뒤집습니다
			MoveSpeed = -MoveSpeed;
		}
	
	// 120 프레임 - 1초 120번 호출, 1초 / 120 = deltatime
	// 30 프레임 - 1초 30번 호출, 1초 / 30 = deltatime
	// 1초에 90도씩 회전
	// 90도 / 120 
	// 90도 / 30
}

void AItem::ResetActorPosition()
{
	SetActorLocation(FVector::ZeroVector);
}

float AItem::GetRotationSpeed() const
{
	return RotationSpeed;
}