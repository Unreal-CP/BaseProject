// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LearnCameraDirectorModify.generated.h"

USTRUCT(BlueprintType)
struct FLearnToggleCamerInfo 
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere, Category = "learn")
	AActor* CameraOne = nullptr;

	UPROPERTY(EditAnywhere, Category = "learn")
	float CameraBlendTime = 0.2f;//作为切换时间0.2s
};

UCLASS()
class BASEPROJECT_API ALearnCameraDirectorModify : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ALearnCameraDirectorModify();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

private:
	//用容器存放摄像机指针
	TArray<FLearnToggleCamerInfo>CameraInfoList;
	float TimeToNextCameraChange = 0.f;
	int32 CameraIndex = 0;
};
