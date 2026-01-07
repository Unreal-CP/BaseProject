// Fill out your copyright notice in the Description page of Project Settings.


#include "Delegate/LearnSingleDelegateActor.h"
#include"Kismet/GameplayStatics.h"

ALearnLocationActor::ALearnLocationActor()
{
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("LocationRoot"));
}

void ALearnLocationActor::BeginPlay()
{
	AActor *ActorPtr = UGameplayStatics::GetActorOfClass(this, ALearnSingleDelegateActor::StaticClass());
	if (ALearnSingleDelegateActor* SingleDelegateActorPtr=Cast<ALearnSingleDelegateActor>(ActorPtr))
	{
		//通过SingleDelegatePrintLocation此委托变量使用BindUObject函数模板绑定委托并调用一次绑定函数
		SingleDelegateActorPtr->SingleDelegatePrintLocation.BindUObject(this,&ALearnLocationActor::PrintLocation);
		SingleDelegateActorPtr->SingleDelegateGetLocation.BindUObject(this, &ALearnLocationActor::GetLocation);

		int32 CurrentHealth = 100;
		int32 CurrentMoney = 10;
		SingleDelegateActorPtr->SingleDelegateGetLocationWithPayload.BindUObject(this, &ALearnLocationActor::GetLocationWithPayload, CurrentHealth, CurrentMoney);
		CurrentHealth = 50;
		CurrentMoney = 5;
	}
}

void ALearnLocationActor::PrintLocation()
{
	FVector MyLocation = GetActorLocation();
	UE_LOG(LogTemp, Warning, TEXT("[%s]__PrintMyLocation:[%s]"), *FString(__FUNCTION__), *MyLocation.ToString());
}

FVector ALearnLocationActor::GetLocation(FString InStr)
{
	FVector MyLocation = GetActorLocation();
	UE_LOG(LogTemp, Warning, TEXT("[%s]__GetMyLocation:[%s]"), *FString(__FUNCTION__), *MyLocation.ToString());
	return MyLocation;
}

//Payload有效载荷
FVector ALearnLocationActor::GetLocationWithPayload(FString InStr, int32 Health, int32 Money)
{
	FVector MyLocation = GetActorLocation();
	UE_LOG(LogTemp, Warning, TEXT("[%s]__MyLocation:[%s]"), *FString(__FUNCTION__), *MyLocation.ToString());
	UE_LOG(LogTemp, Warning, TEXT("[%s]__Health:[%d]--Money:[%d]"), *InStr, Health,Money);
	UE_LOG(LogTemp, Warning, TEXT("[%s]__Mana:[%d]"), *InStr, Mana);
	return MyLocation;
}

// Sets default values
ALearnSingleDelegateActor::ALearnSingleDelegateActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

void ALearnSingleDelegateActor::CallLocationActorPrint()
{
	if (SingleDelegatePrintLocation.IsBound())
	{
		SingleDelegatePrintLocation.Execute();
		//SingleDelegatePrintLocation.Unbind();
	}
	SingleDelegatePrintLocation.ExecuteIfBound();
}

void ALearnSingleDelegateActor::CallLocationActorGet()
{
	FVector MyRecetivedLocation = SingleDelegateGetLocation.Execute(TEXT("My Single Delegate Actor"));
	UE_LOG(LogTemp, Warning, TEXT("[MyRecetivedLocation]__MyLocation:[%s]"), *MyRecetivedLocation.ToString());
}

void ALearnSingleDelegateActor::CallLocationActorGetWithPayload()
{
	FVector MyRecetivedLocation = SingleDelegateGetLocationWithPayload.Execute(TEXT("My Single Delegate Actor"));
	UE_LOG(LogTemp, Warning, TEXT("[MyRecetivedLocation]__MyLocation:[%s]"), *MyRecetivedLocation.ToString());
}

void ALearnSingleDelegateActor::CallMySelfLambda()
{
	SingleDelegateLambda.ExecuteIfBound();
	SingleDelegateLambdaLocation.Execute(TEXT("This is my Lambda."));
}

void ALearnSingleDelegateActor::CallMySelfRaw()
{
	SingleDelegateRaw.ExecuteIfBound();
}

void ALearnSingleDelegateActor::CallMySelfSmartPointer()
{
	SingleDelegateSmartPointer.ExecuteIfBound();
}

void ALearnSingleDelegateActor::CallMySelfSmartPointerSafe()
{
	SingleDelegateSmartPointerSafe.ExecuteIfBound();
}

void ALearnSingleDelegateActor::CallMySelfSmartPointerLambda()
{
	SingleDelegateSmartPointerLambda.ExecuteIfBound();
}

void ALearnSingleDelegateActor::CallMyStaticMethod()
{
	SingleDelegateStaticMethod.ExecuteIfBound();
}

void ALearnSingleDelegateActor::CallMySelfUFunction()
{
	SingleDelegateUFunction.ExecuteIfBound();
}

void ALearnSingleDelegateActor::CallMySelfUObject()
{
	SingleDelegateUObject.ExecuteIfBound();
}

void ALearnSingleDelegateActor::CallMySelfWeakLambda()
{
	SingleDelegateWeakLambda.ExecuteIfBound();
}

void ALearnSingleDelegateActor::CallMySelfReplace()
{
	SingleDelegateReplace.ExecuteIfBound();
	//此处执行FLearnSingleDelegatePrintLocation::CreateUObject(this, &ALearnSingleDelegateActor::MyFunction);此代理
}

void ALearnSingleDelegateActor::CallReplaceMyDelegate()
{
	auto ReplaceDelegate = FLearnSingleDelegatePrintLocation::CreateLambda
	([]()
		{
			UE_LOG(LogTemp, Warning, TEXT("[%s]__Replace!!!!"), *FString(__FUNCTION__));
		}
	);
	SingleDelegateReplace = ReplaceDelegate;
}

void MyStaticMethod()
{
	UE_LOG(LogTemp, Warning, TEXT("[%s]__MyStaticMethod"), *FString(__FUNCTION__));
}


// Called when the game starts or when spawned
void ALearnSingleDelegateActor::BeginPlay()
{
	Super::BeginPlay();
	SingleDelegateLambda.BindLambda
	([]() 
		{
			UE_LOG(LogTemp, Warning, TEXT("[%s]__SingDelegate_Exceute"), *FString(__FUNCTION__));
		}
	);
	SingleDelegateLambdaLocation.BindLambda
	(
		[this](FString Instr)->FVector 
		{
			FVector MyLocation = FVector::ZeroVector;
			UE_LOG(LogTemp, Warning, TEXT("[%s]__MyLocation:[%s]"), *FString(__FUNCTION__), *MyLocation.ToString());
			return MyLocation;
		}
	);

	//FLearnSingRawStruct RawStructPtr此写法，通过取地址将其传入参数会因为函数内部变量而产生崩溃报错！
	//下列写法不好，其会一直无法释放(不会被析构），直到关闭才会释放
	FLearnSingRawStruct* RawStructPtr = new FLearnSingRawStruct();
	int32 PayloadMoney = 32;
	SingleDelegateRaw.BindRaw(RawStructPtr,&FLearnSingRawStruct::RawLocation, PayloadMoney);

	//绑定到智能指针的对象上（此方法会被析构）
	TSharedRef<FLearnSingRawStruct>StructPtr(new FLearnSingRawStruct());
	SmartStructPtr = StructPtr;
	SingleDelegateSmartPointer.BindSP(StructPtr, &FLearnSingRawStruct::SmartLocation);
	SingleDelegateSmartPointerLambda.BindSPLambda(StructPtr, []() 
		{
		UE_LOG(LogTemp, Warning, TEXT("[%s]__SM_Lambda"), *FString(__FUNCTION__));
		}
	);

	SingleDelegateStaticMethod.BindStatic(MyStaticMethod);

	//注意这个智能指针过来作用域会被析构，其他地方没有智能指针对这个对象实例进行保护了！
	TSharedRef<FLearnSingRawStruct,ESPMode::ThreadSafe>StructPtrSafe(new FLearnSingRawStruct());
	SingleDelegateSmartPointerSafe.BindThreadSafeSP(StructPtrSafe, &FLearnSingRawStruct::SmartLocation);//用于线程安全

	SingleDelegateUFunction.BindUFunction(this, TEXT("MyFunction"));
	SingleDelegateUObject.BindUObject(this,&ALearnSingleDelegateActor::MyFunction);
	SingleDelegateWeakLambda.BindWeakLambda(this, []() 
		{
			UE_LOG(LogTemp, Warning, TEXT("[%s]__Bind from WeakLambda"), *FString(__FUNCTION__)); 
		}
	);

	auto MyDelegate=FLearnSingleDelegatePrintLocation::CreateUObject(this, &ALearnSingleDelegateActor::MyFunction);
	SingleDelegateReplace = MyDelegate;//复写操作
}

void ALearnSingleDelegateActor::MyFunction()
{
	UE_LOG(LogTemp, Warning, TEXT("[%s]__Bind from UFunction"), *FString(__FUNCTION__));
}

// Called every frame
void ALearnSingleDelegateActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}
