// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LearnDynamicSingleActor.generated.h"

//动态单播
//动态单播不支持载荷
DECLARE_DYNAMIC_DELEGATE_TwoParams(FLearnDynamicTwo, FString,InName, int32,InMoney);
DECLARE_DYNAMIC_DELEGATE_RetVal_OneParam(int32,FLearnDynamicRetOne,FString, InName);

UCLASS()
class BASEPROJECT_API ALearnDynamicSingleActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ALearnDynamicSingleActor();

	UFUNCTION(BlueprintCallable, Category = "Learn")
	void InitLearnDynamicTwoDelegate(FLearnDynamicTwo InDelegate);

	UFUNCTION(BlueprintCallable, Category = "Learn")
	void CallLearnDynamicTwoDelegate(FString InStr,int32 InMoney);

	UFUNCTION(BlueprintCallable, Category = "Learn")
	void ReleaseLearnDynamicTwoDelegate();


	//绑定
	UFUNCTION(BlueprintCallable, Category = "Learn")
	void InitLearnDynamicOneDelegate(FLearnDynamicRetOne InDelegate);

	//调用
	UFUNCTION(BlueprintCallable, Category = "Learn")
	void CallLearnDynamicOneDelegate(FString InStr);

	//释放
	UFUNCTION(BlueprintCallable, Category = "Learn")
	void ReleaseLearnDynamicOneDelegate();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

protected:
	FLearnDynamicTwo LearnDynamicTwoDelegate;
	FLearnDynamicRetOne LearnDynamicRetOneDelegate;
};
