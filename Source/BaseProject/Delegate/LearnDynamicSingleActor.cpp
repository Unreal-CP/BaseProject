// Fill out your copyright notice in the Description page of Project Settings.


#include "Delegate/LearnDynamicSingleActor.h"

// Sets default values
ALearnDynamicSingleActor::ALearnDynamicSingleActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

void ALearnDynamicSingleActor::InitLearnDynamicTwoDelegate(FLearnDynamicTwo InDelegate)
{
	LearnDynamicTwoDelegate = InDelegate;
}

void ALearnDynamicSingleActor::CallLearnDynamicTwoDelegate(FString InStr, int32 InMoney)
{
	LearnDynamicTwoDelegate.ExecuteIfBound(InStr, InMoney);
}

void ALearnDynamicSingleActor::ReleaseLearnDynamicTwoDelegate()
{
	LearnDynamicTwoDelegate.Clear();
}

void ALearnDynamicSingleActor::InitLearnDynamicOneDelegate(FLearnDynamicRetOne InDelegate)
{
	LearnDynamicRetOneDelegate = InDelegate;
}

void ALearnDynamicSingleActor::CallLearnDynamicOneDelegate(FString InStr)
{
	LearnDynamicRetOneDelegate.Execute(InStr);
}

void ALearnDynamicSingleActor::ReleaseLearnDynamicOneDelegate()
{
	LearnDynamicRetOneDelegate.Clear();
}

// Called when the game starts or when spawned
void ALearnDynamicSingleActor::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ALearnDynamicSingleActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

