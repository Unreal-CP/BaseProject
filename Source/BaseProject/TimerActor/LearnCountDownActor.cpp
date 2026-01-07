// Fill out your copyright notice in the Description page of Project Settings.


#include "TimerActor/LearnCountDownActor.h"
#include"Components/TextRenderComponent.h"
// Sets default values
ALearnCountDownActor::ALearnCountDownActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	CountdownText = CreateDefaultSubobject<UTextRenderComponent>(TEXT("CountdownNumber"));
	CountdownText->SetHorizontalAlignment(EHTA_Center);
	CountdownText->SetWorldSize(150.0f);
	RootComponent = CountdownText;
	CountdownTime = 3;
}

// Called when the game starts or when spawned
void ALearnCountDownActor::BeginPlay()
{
	Super::BeginPlay();
	//先更新
	UpdataTimerDisplay();
	
	GetWorldTimerManager().SetTimer(CountdownTimerHandle, this, &ALearnCountDownActor::AdvanceTimer, 1.0f, true);
}

void ALearnCountDownActor::AdvanceTimer()
{
	--CountdownTime;
	//此处类似递归
	UpdataTimerDisplay();
	if (CountdownTime < 1)
	{
		//倒数完成，停止运行定时器
		GetWorldTimerManager().ClearTimer(CountdownTimerHandle);
		CountdownHasFinshed();//出口
	}
}


// Called every frame
void ALearnCountDownActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ALearnCountDownActor::UpdataTimerDisplay()
{
	CountdownText->SetText(FText::FromString(FString::FromInt(FMath::Max(CountdownTime,0))));
}

//_Implementation表明原生实现
void ALearnCountDownActor::CountdownHasFinshed_Implementation()
{
	//改为特殊读出
	CountdownText->SetText(FText::FromString(TEXT("Finsh!")));
}
