// Fill out your copyright notice in the Description page of Project Settings.


#include "GameCamera/LearnGameCamera.h"

// Sets default values
ALearnGameCamera::ALearnGameCamera()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ALearnGameCamera::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ALearnGameCamera::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	const float TimeBetweenCameraChanges = 2.0f;//硬编码写法
	const float SmoothBlendTime = 0.75f;// 视图混合平滑切换时间
	TimeToNextCameraChange -= DeltaTime;

	if (TimeToNextCameraChange <= 0.0f) //下次更换相机的时间
	{
		TimeToNextCameraChange += TimeBetweenCameraChanges;

		//查找本地玩家控制的Actor
		APlayerController* OurPlayerController = UGameplayStatics::GetPlayerController(this, 0);
		if (OurPlayerController)
		{
			if((OurPlayerController->GetViewTarget()!=CameraOne)&&(CameraOne!=nullptr))//视角不能是摄像机1的视角且摄像机1不是空指针
			{
				//立即切换到摄像机1
				OurPlayerController->SetViewTarget(CameraOne);
			}
			else if ((OurPlayerController->GetViewTarget() != CameraTwo) && (CameraTwo != nullptr))
			{
				//平滑切换到摄像机2
				OurPlayerController->SetViewTargetWithBlend(CameraTwo, SmoothBlendTime);
			}
		}
	}
}

