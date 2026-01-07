// Fill out your copyright notice in the Description page of Project Settings.


#include "TimerActor.h"

// Sets default values
ATimerActor::ATimerActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void ATimerActor::BeginPlay()
{
	Super::BeginPlay();
	//拿到时间管理器
	FTimerManager& ThisTimerManager = GetWorldTimerManager();
	ThisTimerManager.SetTimer(MyTimerHandle, this, &ATimerActor::RepeatingFunction, 1.0f, true, 2.0f);
}

// Called every frame
void ATimerActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ATimerActor::RepeatingFunction()
{
	// 调用该函数达到足够次数后，清空定时器。
	if (--RepeatingCallsRemaining <= 0)//此写法为先减在判断
	{
		GetWorldTimerManager().ClearTimer(MyTimerHandle);

		UE_LOG(LogTemp, Warning, TEXT("Timer End!"));
	}
	// 在此进行一些操作...
}

