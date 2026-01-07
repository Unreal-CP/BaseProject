// Fill out your copyright notice in the Description page of Project Settings.


#include "String/LearnStringActor.h"

// Sets default values
ALearnStringActor::ALearnStringActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

void ALearnStringActor::InitString()
{
	FString TestString = TEXT("This is a str test");
	//FString->FName
	FName TestName = FName(*TestString);

	//FString->FText
	FText TestText = FText::FromString(TestString);

	//FName->FString
	FString BackString1 = TestName.ToString();

	//FText->FString
	FString BackString2 = TestText.ToString();

	//FText->FName
	FName BackName = FName(TestText.ToString());//不能直接转换，需要过度一次 FText->FString->FName
	 
	//FName->FText
	FText BackText = FText::FromName(TestName);

}

void ALearnStringActor::PropertyString()
{
	//float->FString
	float MyFloat = 1000.3f;
	FString FloatString = FString::SanitizeFloat(MyFloat);

	//int32->FString
	int32 MyInt = 99;
	FString IntString = FString::FromInt(MyInt);

	//bool->FString
	bool bMyBool = true;
	FString BoolString = bMyBool ? TEXT("true") : TEXT("false");

	//FVector->FString
	FVector MyLocation = FVector(100.0f, 20.0f, 30.0f);
	FString MyVectorString = MyLocation.ToString();

	//FVector2D->FString
	FVector2D MyVector2D = FVector2D(100.0f, 30.0f);
	FString MyVectorString2D = MyVector2D.ToString();

	//FRotator->FString
	FRotator MyRotator = FRotator(40.f, 50.f, 60.f);
	FString MyRotatorString = MyRotator.ToString();

	//FLinearColor->FString
	FLinearColor MyColor = FLinearColor::Blue;
	FString MyColorString = MyColor.ToString();

	//UObject->FString
	AActor* MyActor = this;
	FString MyActorString = (MyActor != nullptr) ? MyActor->GetName() : FString(TEXT("Name"));//注意GetName中Name不用作为Actor的唯一标准

	//FString->bool
	bool MyBackBool = BoolString.ToBool();

	//FString->int
	int32 MyBackint = FCString::Atoi(*IntString);

	//FString->float
	float MyFloatBool = FCString::Atof(*FloatString);

}

void ALearnStringActor::ModifyString()
{
	FString Str1 = TEXT("Test");
	FString Str2 = TEXT("test");

	bool bEqual = Str1 == Str2;
	bool bEqualCase = Str1.Equals(Str2, ESearchCase::CaseSensitive);

	FString Str=TEXT("UnrealEngine5");
	bool bContainStart=Str.Contains(TEXT("Engine"),ESearchCase::IgnoreCase,ESearchDir::FromStart);//搜索包含Engine的字符串，忽略大小写,从开头开始搜索
	bool bContainEnd=Str.Contains(TEXT("Engine"), ESearchCase::IgnoreCase, ESearchDir::FromEnd);

	int32 StartIndex=Str.Find(TEXT("real"), ESearchCase::IgnoreCase,ESearchDir::FromStart);
	int32 EndIndex = Str.Find(TEXT("real"), ESearchCase::IgnoreCase, ESearchDir::FromEnd);
}

void ALearnStringActor::ModifyString2()
{
    FString Str = TEXT("This is my good code!");
	Str += TEXT("What is your code");
	FString NetString=Str + TEXT("Today is a good day");
	
	TCHAR MyChar = *TEXT("A");
	NetString.AppendChar(MyChar);
	NetString.Append(TEXT("BCD"));
	//NetString.Replace(TEXT("BCD"), TEXT("BCDEF"));
	FString AnotherNetString=NetString.Replace(TEXT("BCD"), TEXT("BCDEF"));
	int32 ReplaceNum=AnotherNetString.ReplaceInline(TEXT("Today"), TEXT("Tomorrow"));
}

void ALearnStringActor::LogString()
{
	float TimeSeconds = 1800.0f;

	//only minutes and seconds are relevant
	const int32 TotalSeconds = FMath::Max(0, FMath::TruncToInt(TimeSeconds) % 3600);
	const int32 NumMinutes = TotalSeconds / 60;
	const int32 NumSeconds = TotalSeconds % 60;

	const FString TimeDesc=FString::Printf(TEXT("%02d:%02d"), NumMinutes, NumSeconds);

}

void ALearnStringActor::OperateString()
{
	FString MyStr=TEXT("This is a test");

	FString LeftStr=MyStr.Left(5);
	FString MidStr=MyStr.Mid(5);
    FString RightStr=MyStr.Right(6);
}

void ALearnStringActor::OperateString2()
{
	FString MyStr=TEXT("MyLife=998");

	FString MyLeftKey = TEXT("");
	FString MyRightKey = TEXT("");

	MyStr.Split(TEXT("="), &MyLeftKey, &MyRightKey);

	FString MyArrayStr = TEXT("MyLife,MyMoney,MyHealth,MyMana");

    TArray<FString> MyStrArray;
	MyArrayStr.ParseIntoArray(MyStrArray, TEXT(","));

	FString UpperStr=MyStrArray[0].ToUpper();
	FString LowerStr=MyStrArray[1].ToLower();
}

void ALearnStringActor::OperateURL()
{
	FString iFlyTekURL=TEXT("ws://spark-api.xf-fun.com/v4.0/chat");
	TArray<FString>URLParts;
	iFlyTekURL.ParseIntoArray(URLParts, TEXT("/"), true);
	FString URLDomain=URLParts[1];
	FString URLPath = TEXT("");
    for (int32 Index = 0; Index < URLParts.Num(); Index++)
    { 
        if (Index> 1)
        {
            URLPath += TEXT("/");
			URLPath += URLParts[Index];
        }
    }
}

void ALearnStringActor::TransformString()
{
	FString Str = TEXT("This is code");
	char* MyAnsiChar=TCHAR_TO_ANSI(*Str);
	FString MyBackStr=ANSI_TO_TCHAR(MyAnsiChar);

	FString StrUTF8=TEXT("This is code声明");
	char*MyAnsiCharUTF8 =TCHAR_TO_UTF8(*StrUTF8);
	FString MyBackStrUTF8 =UTF8_TO_TCHAR(MyAnsiCharUTF8);

	
	FString StrLong = TEXT("This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明");
	//不要使用UTF8_TO_TCHAR，会丢失数据，例如此时过长的字符串
	char* MyAnsiCharLong = TCHAR_TO_UTF8(*StrLong);
	FString MyBackStrLong = UTF8_TO_TCHAR(MyAnsiCharLong);

	//错误用法（会因为生命周期导致未知错误）
	WrongUse(MyAnsiCharUTF8);
}

void ALearnStringActor::FNameTest()
{
	FName MyName1 = FName(TEXT("OnlyTest"));
	FName MyName2 = FName(TEXT("OnlyTest"));

	bool bEqual = MyName1 == MyName2;
	int32 CompareResult = MyName1.Compare(MyName2);

	//FName不要运用到网络同步中，网络同步应该用FString
	if (FName(TEXT("pelvis"), FNAME_Find) != NAME_None)
	{
        UE_LOG(LogTemp, Warning, TEXT("pelvis"));
	}
	if (FName(TEXT("OnlyTest"), FNAME_Find) != NAME_None)
	{
		UE_LOG(LogTemp, Warning, TEXT("OnlyTest"));
	}
}

#define LOCTEXT_NAMESPACE "LearnStringActor"//此处标准写法应该将其放在文件头和尾部
FText ALearnStringActor::FTestTest()
{
	FText MyCodeText = LOCTEXT("OwnCode","MyCode");
	//FText MyCodeTypeText = LOCTEXT("OwnCodeType", "MyCodeType","XXXCode");
	return MyCodeText;
}
FText ALearnStringActor::FTestFormat()
{
	FString PlayerName=TEXT("MyCode");
	FText::Format(LOCTEXT("PlayerNamefMT", "{0} is really cool"), FText::FromString(PlayerName));
	FText NumText=FText::AsNumber(15689.33f);
	FText PercentText= FText::AsPercent(0.33f);
	FText MemoryText = FText::AsMemory(1234);
	FText MoneyText=FText::AsCurrencyBase(1234,TEXT("EUR"));
	FDateTime MyDateTime=FDateTime::Now();
	FDateTime::UtcNow();
	FText DateText=FText::AsDate(MyDateTime);
	FText TimeText=FText::AsTime(MyDateTime);
	return FText();
}
#undef LOCTEXT_NAMESPACE
void ALearnStringActor::WrongUse(char* InStr)
{
}

void ALearnStringActor::TransformStringRight()
{
	FString StrLong = TEXT("This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明,This is code声明");
	FTCHARToUTF8 Convert(*StrLong);
	TArray<uint8>Data;
	Data.Append((uint8*)Convert.Get(), Convert.Length());
	FUTF8ToTCHAR BackConvert((const ANSICHAR*)Data.GetData(), Data.Num());
	FString UTF8Text(BackConvert.Length(), BackConvert.Get());

	//高级写法
	auto UTF8String = StringCast<UTF8CHAR>(*StrLong);
	TArray<uint8>NewMethodData;
	NewMethodData.SetNum(UTF8String.Length());
	FMemory::Memcpy(NewMethodData.GetData(),UTF8String.Get(),UTF8String.Length());
	auto Cnv = StringCast<TCHAR>((const UTF8CHAR*)NewMethodData.GetData(),NewMethodData.Num());//UTF8CHAR如果换为ANSICHAR，对中文会乱码;NewMethodData.Num()用于应对转码后最后会多生成|
	FString FinalStr(Cnv.Get(), Cnv.Length());
}

// Called when the game starts or when spawned
void ALearnStringActor::BeginPlay()
{ 
	Super::BeginPlay();

	//推荐第一种写法
	FString TestString1 = FString(TEXT("This is a test"));
	FString TestString2 = TEXT("This is a test");
	FString TestString3 = "This is a test";
	
}

// Called every frame
void ALearnStringActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

