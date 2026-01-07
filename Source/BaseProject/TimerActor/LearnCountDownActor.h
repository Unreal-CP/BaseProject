// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include"Engine/TimerHandle.h"
#include "LearnCountDownActor.generated.h"

UCLASS()
class BASEPROJECT_API ALearnCountDownActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ALearnCountDownActor();
	//渲染组件
	class UTextRenderComponent* CountdownText;
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	void AdvanceTimer();
	void UpdataTimerDisplay();

	UFUNCTION(BlueprintNativeEvent)
	void CountdownHasFinshed();

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

protected:
	//可在编辑器进行修改
	UPROPERTY(EditAnywhere)
	int32 CountdownTime;

	FTimerHandle CountdownTimerHandle;
};
