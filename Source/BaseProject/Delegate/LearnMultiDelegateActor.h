// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LearnMultiDelegateActor.generated.h"

DECLARE_MULTICAST_DELEGATE_OneParam(FLearnMulityDelegate,FString)

UCLASS()
class BASEPROJECT_API ALearnMultiExecuterActor : public AActor
{
	GENERATED_BODY()
public:
	ALearnMultiExecuterActor();
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
public:
	void Work(FString InFString, int32 InHealth);//函数签名

public:
	FGuid MyActorID ;
protected:
	FDelegateHandle  MyDelegateHandle;//内部使用变量
};


class FLearnMultiRawStructSafe :public TSharedFromThis<FLearnMultiRawStructSafe, ESPMode::ThreadSafe>
{
public:
	FLearnMultiRawStructSafe()
	{
		UE_LOG(LogTemp, Warning, TEXT("FLearnMultiRawStructSafe_Constructed"));
	}

	virtual ~FLearnMultiRawStructSafe()
	{
		UE_LOG(LogTemp, Warning, TEXT("FLearnMultiRawStructSafe_Destructor"));
	}

	void PrintSPStr(FString InStr)
	{
		UE_LOG(LogTemp, Warning, TEXT("SPSafe.InStr:[%s]"), *InStr);
	}
};


class FLearnMultiRawStruct:public TSharedFromThis<FLearnMultiRawStruct>//共享指针写法
{
public:
	FLearnMultiRawStruct()
	{
		UE_LOG(LogTemp, Warning, TEXT("FLearnMultiRawStruct_Constructed"));
	}
	virtual ~FLearnMultiRawStruct()
	{
		UE_LOG(LogTemp, Warning, TEXT("FLearnMultiRawStruct_Destructor"));
	}

	void PrintStr(FString InStr)
	{
		UE_LOG(LogTemp, Warning, TEXT("Raw.InStr:[%s]"), *InStr);
	}

	void PrintSPStr(FString InStr)
	{
		UE_LOG(LogTemp, Warning, TEXT("SP.InStr:[%s]"), *InStr);
	}

	void InitDelegate(class ALearnMultiDelegateActor* InActor);
};

//多播
UCLASS()
class BASEPROJECT_API ALearnMultiDelegateActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ALearnMultiDelegateActor();

	UFUNCTION(BlueprintCallable, Category = "Learn")
	void CallSimpleMulti();

	UFUNCTION(BlueprintCallable, Category = "Learn")
	void CallMoreMulti();

	UFUNCTION()
	void MyUFUNCTION(FString InStr);

	void PrintInStr(FString InStr);
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

public:
	FLearnMulityDelegate MulityDelegate;
	FLearnMulityDelegate MulityMoreDelegate;
protected:
	TSharedPtr< FLearnMultiRawStruct>SmartPtr;//共享指针
	FLearnMultiRawStruct* RawStruct=nullptr;//在整个生命周期都有效

	TSharedPtr< FLearnMultiRawStructSafe,ESPMode::ThreadSafe>SmartPtrSafe;//共享指针
};
