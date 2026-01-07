// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "LearnPawnWithCamera.generated.h"

UCLASS()
class BASEPROJECT_API ALearnPawnWithCamera : public APawn
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	ALearnPawnWithCamera();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

protected:
	// 输入函数(呈现承前启后的作用）处理动作映射
	void MoveForward(float AxisValue);
	void MoveRight(float AxisValue);
	void PitchCamera(float AxisValue);//摄像机俯仰
	void YawCamera(float AxisValue);//摄像机偏转
	void ZoomIn();
	void ZoomOut();

protected:
	//前向声明class可以避免头文件重复而导致的冲突
	UPROPERTY(EditAnywhere)
	class UStaticMeshComponent* StaticMeshComp;

	UPROPERTY(EditAnywhere)
	class USpringArmComponent* SpringArmComp;

	UPROPERTY(EditAnywhere)
	class UCameraComponent* CameraComp;

	//输入变量
	FVector2D MovementInput;
	FVector2D CameraInput;
	float ZoomFactor=1.0f;
	bool bZoomingIn=false;
};
