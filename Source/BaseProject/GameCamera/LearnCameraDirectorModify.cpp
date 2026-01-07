// Fill out your copyright notice in the Description page of Project Settings.


#include "GameCamera/LearnCameraDirectorModify.h"
#include"Kismet/GameplayStatics.h"//蓝图静态函数库
#include"Camera/CameraActor.h"

// Sets default values
ALearnCameraDirectorModify::ALearnCameraDirectorModify()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ALearnCameraDirectorModify::BeginPlay()
{
	Super::BeginPlay();
	TArray<AActor*>MyCameraActors;//存放摄像机
	UGameplayStatics::GetAllActorsOfClass(this,ACameraActor::StaticClass(),MyCameraActors);//获取ACameraActor类的对象然后将其输入到自定义的MyCameraActors容器

	CameraInfoList.Empty();

	//下列代码可以单独抽取出来作为一个方法更新场景里相机信息
	check(MyCameraActors.Num() > 1);//用check判断如果不成立则用崩溃报错
	for(int32 Index=0;Index<MyCameraActors.Num();Index++)
	{
		//向 CameraInfoList 添加一个新元素，并使用 FLearnToggleCamerInfo引用进行初始化。
		FLearnToggleCamerInfo& CameraInfo = CameraInfoList.AddDefaulted_GetRef();
		CameraInfo.CameraOne = MyCameraActors[Index];
		//CameraInfo.CameraBlendTime = Index / 4.f;

	}
	//CameraIndex = 0;
}

// Called every frame
void ALearnCameraDirectorModify::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	const float TimeBetweenCameraChanges = 2.0f;//硬编码写法
	TimeToNextCameraChange -= DeltaTime;
	if (TimeToNextCameraChange <= 0.0f) 
	{
		TimeToNextCameraChange += TimeBetweenCameraChanges;
		++CameraIndex;
		if (CameraIndex > CameraInfoList.Num() - 1)//判断是否超出最大值 
		{
			CameraIndex = 0;
		}
	}
	//查找本地玩家控制的Actor
	APlayerController* OurPlayerController = UGameplayStatics::GetPlayerController(this, 0);

	AActor* NextCamera = CameraInfoList[CameraIndex].CameraOne;
	float NextBlendTime = CameraInfoList[CameraIndex].CameraBlendTime;

	//判断玩家和相机是否存在
	if(OurPlayerController&&NextCamera)
	{
		OurPlayerController->SetViewTargetWithBlend(NextCamera, NextBlendTime);
	}
}

