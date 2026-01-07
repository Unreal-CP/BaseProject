 // Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LearnDynamicMulityDelegateActor.generated.h"

//动态多播
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FLearnDynamicMultiThree, FString, InName, int32, InHealth, int32, InMana);


UCLASS()
class BASEPROJECT_API ALearnDynamicMulityDelegateActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ALearnDynamicMulityDelegateActor();

	//不是正常操作（骚操作）
	//void InitLearnDynamicMultiThree(FLearnDynamicMultiThree InDelegate);

	//执行函数
	UFUNCTION(BlueprintCallable, Category = "Learn")
	void CallExcuteDynamicMultiThreeRight(FString InName, int32 InHealth, int32 InMana);

	UFUNCTION()
	void WorkDynamicNative(FString InName, int32 InHealth, int32 InMana);
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

protected:
	FLearnDynamicMultiThree LearnDynamicMultiThree;

	UPROPERTY(BlueprintAssignable)
	FLearnDynamicMultiThree LearnDynamicMultiThreeRight;
};
