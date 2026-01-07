// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LearnStringActor.generated.h"

UCLASS()
class BASEPROJECT_API ALearnStringActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ALearnStringActor();

	UFUNCTION(BlueprintCallable, Category = "Learn")
	void InitString();

	UFUNCTION(BlueprintCallable, Category = "Learn")
	void PropertyString();

	UFUNCTION(BlueprintCallable, Category = "Learn")
	void ModifyString();

	UFUNCTION(BlueprintCallable, Category = "Learn")
	void ModifyString2();

	UFUNCTION(BlueprintCallable, Category = "Learn")
	void LogString();

	UFUNCTION(BlueprintCallable, Category = "Learn")
	void OperateString();

	UFUNCTION(BlueprintCallable, Category = "Learn")
	void OperateString2();

	UFUNCTION(BlueprintCallable, Category = "Learn")
	void OperateURL();

	UFUNCTION(BlueprintCallable, Category = "Learn")
	void TransformString();

	UFUNCTION(BlueprintCallable, Category = "Learn")
	void FNameTest();

	UFUNCTION(BlueprintCallable, Category = "Learn")
	FText FTestTest();

	UFUNCTION(BlueprintCallable, Category = "Learn")
	FText FTestFormat();

	void WrongUse(char* InStr);
	void TransformStringRight();
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
