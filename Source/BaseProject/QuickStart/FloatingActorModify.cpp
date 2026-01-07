// Fill out your copyright notice in the Description page of Project Settings.


#include "QuickStart/FloatingActorModify.h"

// Sets default values
AFloatingActorModify::AFloatingActorModify()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	VisualMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));//创建Object
	VisualMesh->SetupAttachment(RootComponent);//根组件
	//根组件另一种写法：RootComponent = VisualMesh;
	

	//不推荐此写法
	//静态网格体Copy Reference：/Script/Engine.StaticMesh'/Game/StarterContent/Shapes/Shape_Cube.Shape_Cube'
	//静态网格体Copy Reference：/Script/Engine.StaticMesh'/Game/StarterContent/Shapes/Shape_Cone.Shape_Cone'
	//static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeVisualAsset(TEXT("/Game/StarterContent/Shapes/Shape_Cone.Shape_Cone"));


}

// Called when the game starts or when spawned
void AFloatingActorModify::BeginPlay()
{
	Super::BeginPlay();
	//注意BeginPlay一定要调用Super::BeginPlay()

	if (NewMesh)
	{
		VisualMesh->SetStaticMesh(NewMesh);
		VisualMesh->SetRelativeLocation(FVector(0.0f, 0.0f, 0.0f));
	}
}

// Called every frame
void AFloatingActorModify::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	FVector NewLocation = GetActorLocation();
	FRotator NewRotation = GetActorRotation();
	float RunningTime = GetGameTimeSinceCreation();//得到在世界的时间从创建开始
	float DeltaHeight = (FMath::Sin(RunningTime + DeltaTime) - FMath::Sin(RunningTime));
	NewLocation.Z += DeltaHeight * FloatSpeed;       //Scale our height by a factor of 20，高度变化，系数放大20倍
	float DeltaRotation = DeltaTime * RotationSpeed;	//Rotate by 20 degrees per second旋转变化
	NewRotation.Yaw += DeltaRotation;
	SetActorLocationAndRotation(NewLocation, NewRotation);
}

