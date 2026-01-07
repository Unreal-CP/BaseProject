// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include"Kismet/GameplayStatics.h"
#include "LearnGameCamera.generated.h"

UCLASS()
class BASEPROJECT_API ALearnGameCamera : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ALearnGameCamera();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

protected:
	UPROPERTY(EditAnywhere, Category = "learn")
	AActor* CameraOne;

	UPROPERTY(EditAnywhere, Category = "learn")
	AActor* CameraTwo;

	//下次更换相机的时间
	float TimeToNextCameraChange=0.f;
};
