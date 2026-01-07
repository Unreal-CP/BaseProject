// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LearnSingleDelegateActor.generated.h"

//单播
DECLARE_DELEGATE(FLearnSingleDelegatePrintLocation);//定义
DECLARE_DELEGATE_RetVal_OneParam(FVector,FLearnSingleDelegateGetLocation,FString);

UCLASS()
class BASEPROJECT_API ALearnLocationActor : public AActor
{
	GENERATED_BODY()

public:
	ALearnLocationActor();

protected:
	virtual void BeginPlay() override;


	void PrintLocation();
	FVector GetLocation(FString InStr);
	FVector GetLocationWithPayload(FString InStr,int32 Health,int32 Money);
	int32 Mana = 99;
};

class FLearnSingRawStruct
{
public:
	FLearnSingRawStruct() 
	{
		UE_LOG(LogTemp, Warning, TEXT("LearnSingRawStruct_Constructed"));
	}
	virtual ~FLearnSingRawStruct()
	{
		UE_LOG(LogTemp, Warning, TEXT("LearnSingRawStruct_Destructor"));
	}

	void RawLocation(int32 InPayLoadMoney)
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s]__LearnSingRawStruct__%d"), *FString(__FUNCTION__), InPayLoadMoney);
	}
	void SmartLocation()
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s]__LearnSingRawStruct"), *FString(__FUNCTION__));
	}
};


UCLASS()
class BASEPROJECT_API ALearnSingleDelegateActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ALearnSingleDelegateActor();

	UFUNCTION(BlueprintCallable, Category = "Learn")
	void CallLocationActorPrint();

	UFUNCTION(BlueprintCallable, Category = "Learn")
	void CallLocationActorGet();

	UFUNCTION(BlueprintCallable, Category = "Learn")
	void CallLocationActorGetWithPayload();

	UFUNCTION(BlueprintCallable, Category = "Learn")
	void CallMySelfLambda();

	UFUNCTION(BlueprintCallable, Category = "Learn")
	void CallMySelfRaw();

	UFUNCTION(BlueprintCallable, Category = "Learn")
	void CallMySelfSmartPointer();

	UFUNCTION(BlueprintCallable, Category = "Learn")
	void CallMySelfSmartPointerSafe();

	UFUNCTION(BlueprintCallable, Category = "Learn")
	void CallMySelfSmartPointerLambda();

	UFUNCTION(BlueprintCallable, Category = "Learn")
	void CallMyStaticMethod();

	UFUNCTION(BlueprintCallable, Category = "Learn")
	void CallMySelfUFunction();

	UFUNCTION(BlueprintCallable, Category = "Learn")
	void CallMySelfUObject();

	UFUNCTION(BlueprintCallable, Category = "Learn")
	void CallMySelfWeakLambda();

	UFUNCTION(BlueprintCallable, Category = "Learn")
	void CallMySelfReplace();

	UFUNCTION(BlueprintCallable, Category = "Learn")
	void CallReplaceMyDelegate();
	/*
	可以使用此C++写法void CallReplaceMyDelegate(FLearnSingleDelegatePrintLocation InReplaceDelegate); 但其无法暴露给蓝图，且其不是动态的
	void ALearnSingleDelegateActor::CallReplaceMyDelegate(FLearnSingleDelegatePrintLocation InReplaceDelegate)
	{
		SingleDelegateReplace = InReplaceDelegate;
	}
	*/

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	//如果使用BindUFunction函数必须具有UFUNCTION
	UFUNCTION()
	void MyFunction();

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

public:
	FLearnSingleDelegatePrintLocation SingleDelegatePrintLocation;//实例化
	FLearnSingleDelegateGetLocation SingleDelegateGetLocation;
	FLearnSingleDelegateGetLocation SingleDelegateGetLocationWithPayload;//负载

	FLearnSingleDelegatePrintLocation SingleDelegateLambda;
	FLearnSingleDelegateGetLocation SingleDelegateLambdaLocation;

	FLearnSingleDelegatePrintLocation SingleDelegateRaw;
	FLearnSingleDelegatePrintLocation SingleDelegateSmartPointer;
	FLearnSingleDelegatePrintLocation SingleDelegateSmartPointerSafe;
	TSharedPtr<FLearnSingRawStruct>SmartStructPtr;
	FLearnSingleDelegatePrintLocation SingleDelegateSmartPointerLambda;
	FLearnSingleDelegatePrintLocation SingleDelegateStaticMethod;

	FLearnSingleDelegatePrintLocation SingleDelegateUFunction;
	FLearnSingleDelegatePrintLocation SingleDelegateUObject;
	FLearnSingleDelegatePrintLocation SingleDelegateWeakLambda;
	FLearnSingleDelegatePrintLocation SingleDelegateReplace;
};
