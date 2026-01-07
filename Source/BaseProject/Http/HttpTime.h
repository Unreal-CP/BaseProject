#pragma once

#include "CoreMinimal.h"
#include "HttpModule.h"         // HTTP模块核心功能
#include "Interfaces/IHttpRequest.h"  // HTTP请求接口
#include "Interfaces/IHttpResponse.h" // HTTP响应接口
#include "Kismet/BlueprintAsyncActionBase.h" // 异步操作基类
#include "HttpTime.generated.h" // Unreal的反射代码生成

// 网络时间API示例：
// https://api.m.taobao.com/rest/api3.do?api=mtop.common.getTimestamp
// http://47.108.203.10:8036/NetTime

/**
 * 网络时间源类型枚举
 * 可扩展更多时间API
 */
UENUM(BlueprintType)
enum class ENetTimeType : uint8
{
    Local UMETA(DisplayName = "LocalTimeAPI"),   // 使用本地系统时间
    TaoBao UMETA(DisplayName = "TaobaoTimeAPI"), // 淘宝网络时间API
    Server UMETA(DisplayName = "ServerTimeAPI"), // 自定义服务器时间API
    MaxNum UMETA(Hidden) // 枚举结束标记（隐藏）
};

// API响应中的data部分数据结构
USTRUCT(BlueprintType)
struct BASEPROJECT_API FNetTimeRespDataInfo
{
    GENERATED_BODY()
public:
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NetTime")
    FString t = TEXT(""); // 时间戳字符串（毫秒级）
};

// 完整的API响应消息结构
USTRUCT(BlueprintType)
struct BASEPROJECT_API FNetTimeRespMessage
{
    GENERATED_BODY()
public:
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NetTime")
    FString api = TEXT(""); // API名称

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NetTime")
    FString v = TEXT("");   // API版本号

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NetTime")
    TArray<FString> ret;    // 返回状态码数组

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NetTime")
    FNetTimeRespDataInfo data; // 时间数据部分
};

/**
 * 最终返回给用户的时间信息结构
 */
USTRUCT(BlueprintType)
struct BASEPROJECT_API FNetTimeRespInfo
{
    GENERATED_BODY()
public:
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NetTime")
    FDateTime BeijingDateTime = FDateTime(); // 北京时间（UTC+8）

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NetTime")
    FDateTime UTCDateTime = FDateTime();     // UTC标准时间

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NetTime")
    FNetTimeRespMessage RespMessage;         // 原始API响应结构

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NetTime")
    FString RawMessage = TEXT("");           // 原始JSON响应字符串
};

// 声明异步操作的动态多播委托
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(
    FNetTimeDelegate,        // 委托名称
    FGuid, AsyncID,          // 异步操作唯一ID
    bool, bResult,           // 操作是否成功
    FString, Message,        // 结果消息
    FNetTimeRespInfo, RespInfo // 时间信息结构
);

/**
 * 异步获取网络时间的操作类
 * 继承自BlueprintAsyncActionBase以支持蓝图异步操作
 */
UCLASS(meta = (HideThen = true)) // 隐藏基类的Then节点
class BASEPROJECT_API UHttpTimeAsyncAction : public UBlueprintAsyncActionBase
{
    GENERATED_BODY()
public:
    // 构造函数
    UHttpTimeAsyncAction(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

    // 析构函数
    virtual ~UHttpTimeAsyncAction();

    /**
     * 蓝图调用的静态创建函数
     * @param WorldContextObject 世界上下文对象（自动获取）
     * @param InNetTimeType 选择的时间源类型
     * @return 创建的异步操作实例
     */
    UFUNCTION(BlueprintCallable,
        meta = (BlueprintInternalUseOnly = "true",
            WorldContext = "WorldContextObject",
            DisplayName = "HttpTimeAsyncAction",
            Keywords = "Sample Net Time"),
        Category = "|NetTime")
    static UHttpTimeAsyncAction* HttpTimeAsyncAction(
        UObject* WorldContextObject,
        ENetTimeType InNetTimeType);

public:
    // 激活异步操作（覆盖基类方法）
    virtual void Activate() override;

private:
    // 内部激活方法（实际业务逻辑）
    void Activate_Internal();

public:
    // 委托：无论成功失败都会执行
    UPROPERTY(BlueprintAssignable)
    FNetTimeDelegate Then;

    // 委托：请求成功时执行
    UPROPERTY(BlueprintAssignable)
    FNetTimeDelegate OnSuccess;

    // 委托：请求失败时执行
    UPROPERTY(BlueprintAssignable)
    FNetTimeDelegate OnFail;

protected:
    // 发送HTTP请求到指定URL
    void SendHttp(const FString& InServerURL);

    // HTTP响应回调
    void OnHttpRespReceived(
        FHttpRequestPtr HttpRequest,
        FHttpResponsePtr HttpResponse,
        bool bSucceeded,
        FGuid InAsyncID);

    // 触发成功回调
    void CallOnSuccess(
        FGuid InAsyncID,
        bool bInResult,
        FString InMessage,
        FNetTimeRespInfo PRRespInfo);

    // 触发失败回调
    void CallOnFail(
        FGuid InAsyncID,
        bool bInResult,
        FString InMessage,
        FNetTimeRespInfo PRRespInfo);

    // 释放资源并准备销毁对象
    void RealeaseResources();

protected:
    FGuid AsyncID = FGuid::NewGuid();      // 异步操作唯一标识
    ENetTimeType NetTimeType = ENetTimeType::Local; // 当前使用的时间源类型
};