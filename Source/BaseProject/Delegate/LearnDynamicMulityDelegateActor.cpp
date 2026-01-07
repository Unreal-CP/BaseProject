// Fill out your copyright notice in the Description page of Project Settings.


#include "Delegate/LearnDynamicMulityDelegateActor.h"

// Sets default values
ALearnDynamicMulityDelegateActor::ALearnDynamicMulityDelegateActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

/*void ALearnDynamicMulityDelegateActor::InitLearnDynamicMultiThree(FLearnDynamicMultiThree InDelegate)
{
	LearnDynamicMultiThree = InDelegate;
}*/

void ALearnDynamicMulityDelegateActor::CallExcuteDynamicMultiThreeRight(FString InName, int32 InHealth, int32 InMana)
{
	//进行广播演示
	LearnDynamicMultiThreeRight.Broadcast(InName, InHealth, InMana);
}

void ALearnDynamicMulityDelegateActor::WorkDynamicNative(FString InName, int32 InHealth, int32 InMana)
{
	UE_LOG(LogTemp, Warning, TEXT("WorkDynamicNative"));
}

// Called when the game starts or when spawned
void ALearnDynamicMulityDelegateActor::BeginPlay()
{
	Super::BeginPlay();
	
	LearnDynamicMultiThreeRight.AddDynamic(this, &ALearnDynamicMulityDelegateActor::WorkDynamicNative);
}

// Called every frame
void ALearnDynamicMulityDelegateActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

