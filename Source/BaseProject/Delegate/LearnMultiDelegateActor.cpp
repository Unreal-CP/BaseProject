// Fill out your copyright notice in the Description page of Project Settings.


#include "Delegate/LearnMultiDelegateActor.h"
#include"Kismet/GameplayStatics.h"

ALearnMultiExecuterActor::ALearnMultiExecuterActor()
{
	
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	MyActorID = FGuid::NewGuid();
}

void ALearnMultiExecuterActor::BeginPlay()
{
	AActor* ActorPtr = UGameplayStatics::GetActorOfClass(this, ALearnMultiDelegateActor::StaticClass());
	if (ALearnMultiDelegateActor* MultiDelegateActorPtr = Cast<ALearnMultiDelegateActor>(ActorPtr))
	{
		int32 Health = 100;//用于负载
		MyDelegateHandle=MultiDelegateActorPtr->MulityDelegate.AddUObject(this, &ALearnMultiExecuterActor::Work,Health);
	}
}

void ALearnMultiExecuterActor::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);

	AActor* ActorPtr = UGameplayStatics::GetActorOfClass(this, ALearnMultiDelegateActor::StaticClass());
	if (ALearnMultiDelegateActor* MultiDelegateActorPtr = Cast<ALearnMultiDelegateActor>(ActorPtr))
	{
		MultiDelegateActorPtr->MulityDelegate.Remove(MyDelegateHandle);//解除委托
	}
}

void ALearnMultiExecuterActor::Work(FString InFString, int32 InHealth)
{
	UE_LOG(LogTemp, Warning, TEXT("ID:[%s],InStr:[%s],Health:[%d]"), *MyActorID.ToString(), *InFString,InHealth);//ToString是类型转换
}


// Sets default values
ALearnMultiDelegateActor::ALearnMultiDelegateActor()
{
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("LocationRoot"));
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

void ALearnMultiDelegateActor::CallSimpleMulti()
{
	//MulityDelegate.IsBound();
	//MulityDelegate.IsBoundToObject();
	MulityDelegate.Broadcast("This is SimpleMulti");
}

void ALearnMultiDelegateActor::CallMoreMulti()
{
	MulityMoreDelegate.Broadcast("This is MoreMulti");
}

void ALearnMultiDelegateActor::MyUFUNCTION(FString InStr)
{
	UE_LOG(LogTemp, Warning, TEXT("[%s]__MyUFUNCTION"), *InStr);
}

void ALearnMultiDelegateActor::PrintInStr(FString InStr)
{
	UE_LOG(LogTemp, Warning, TEXT("[%s]__PrintInStr"), *InStr);
}

void MyMultiStaticMethod(FString InStr)
{
	UE_LOG(LogTemp, Warning, TEXT("[%s]__MyMultiStaticMethod"), *InStr);
}

// Called when the game starts or when spawned
void ALearnMultiDelegateActor::BeginPlay()
{
	Super::BeginPlay();
	
	MulityMoreDelegate.AddLambda
	(
		[](FString InStr) 
		{
			UE_LOG(LogTemp, Warning, TEXT("Lambda.InStr:[%s]") ,* InStr);
		}
	);

	if (!RawStruct)
	{
		RawStruct = new FLearnMultiRawStruct();
	}

	MulityMoreDelegate.AddRaw(RawStruct,&FLearnMultiRawStruct::PrintStr);

	//TShaderRef<FLearnMultiRawStruct>SmartStructPointer(new FLearnMultiRawStruct());
	TSharedRef<FLearnMultiRawStruct>SmartStructPtr(new FLearnMultiRawStruct);
	SmartPtr = SmartStructPtr;
	MulityMoreDelegate.AddSP(SmartStructPtr,&FLearnMultiRawStruct::PrintSPStr);//绑定智能指针及其方法

	SmartStructPtr->InitDelegate(this);//此处this传的是ALearnMultiDelegateActor的指针

	MulityMoreDelegate.AddStatic(MyMultiStaticMethod);

	TSharedRef<FLearnMultiRawStructSafe,ESPMode::ThreadSafe>SmartStructPtrSafe(new FLearnMultiRawStructSafe);
	SmartPtrSafe = SmartStructPtrSafe;
	MulityMoreDelegate.AddThreadSafeSP(SmartStructPtrSafe,&FLearnMultiRawStructSafe::PrintSPStr);//线程安全

	MulityMoreDelegate.AddUFunction(this,TEXT("MyUFUNCTION"));
	MulityMoreDelegate.AddUObject(this,&ALearnMultiDelegateActor::PrintInStr);

	MulityMoreDelegate.AddWeakLambda
	(
		this, [](FString InStr) 
		{
			UE_LOG(LogTemp, Warning, TEXT("WeakLambda.InStr:[%s]"), *InStr);
		}
	);
}

void ALearnMultiDelegateActor::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	MulityDelegate.Clear();
	MulityMoreDelegate.Clear();
	if (RawStruct)
	{
		delete RawStruct;
		RawStruct = nullptr;
	}
}

// Called every frame
void ALearnMultiDelegateActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void FLearnMultiRawStruct::InitDelegate(ALearnMultiDelegateActor* InActor)
{
	//InActor找到MulityMoreDelegate这个代理，这里的this指针指的是FLearnMultiRawStruct
	InActor->MulityMoreDelegate.AddSPLambda
	(
		this, [](FString InStr)
		{
			UE_LOG(LogTemp, Warning, TEXT("SP—Lambda.InStr:[%s]"), *InStr);
		}
	);
}
