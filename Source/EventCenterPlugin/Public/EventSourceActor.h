#pragma once

// Unreal Core
#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"

// RedisPlugin
#include "RedisObject.h"

// BlueprintWebSocketPlugin
// Docs: https://github.com/Pandoa/BlueprintWebSocket
#include "BlueprintWebSocketWrapper.h"

// EventCenterPlugin
#include "EventSourceActor.generated.h"

DECLARE_LOG_CATEGORY_EXTERN(EventSourceLog, Log, All);

/**
 * AEventSourceActor
 *
 * Manages an underlying Redis pubsub subscription and coordinates dispatch to other actors.
 */

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FMySubscriberDelegate, FString, Channel, FString, Message);

// NB(bt): "Blueprintable" seems to remove the ability to add BP event nodes.
UCLASS()
class EVENTCENTERPLUGIN_API AEventSourceActor : public AActor
{
	GENERATED_BODY()

public:

	AEventSourceActor();
	~AEventSourceActor();

	/** Redis Hostname */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "EventCenter")
		FString redisHost;

	/** Redis Port */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "EventCenter")
		int32 redisPort = 6379;

	/** Redis Password */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "EventCenter")
		FString redisPassword;

	/** Construct Redis Object.*/
	UFUNCTION(BlueprintCallable, Category = "EventCenter")
		void ConstructClient();

	/** Connect to Redis.*/
	UFUNCTION(BlueprintCallable, Category = "EventCenter")
		void Init();

	/** Subscribe to a named Redis PubSub channel. */
	UFUNCTION(BlueprintCallable, Category = "EventCenter")
		void Subscribe(const FString& Channel);

	/** Unsubscribe from a named Redis PubSub channel. */
	UFUNCTION(BlueprintCallable, Category = "EventCenter")
		void Unsubscribe(const FString& Channel);

	/** Again, what do. */
	UPROPERTY(BlueprintAssignable)
		FMySubscriberDelegate MyDelegate;

	/** Set up websockets.*/
	UFUNCTION(BlueprintCallable, Category = "EventCenter")
	void SetupWebSockets();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	virtual void BeginDestroy() override;

	// websocket callbacks
	UFUNCTION() void OnConnected();
	UFUNCTION() void OnConnectionError(const FString& Error);
	UFUNCTION() void OnClosed(int64 StatusCode, const FString& Reason, bool bWasClean);
	UFUNCTION() void OnMessage(const FString& Message);
	UFUNCTION() void OnRawMessage(const TArray<uint8>& Data, int32 BytesRemaining);
	UFUNCTION() void OnMessageSent(const FString& Message);

private:
	URedisObject* redis;
	
	UPROPERTY()
	UBlueprintWebSocket* WebSocket;

	// Handle callbacks.
	// NB(bt): Declared 'UFUNCTION()' so reflection enables as a delegate callback.
	UFUNCTION()
	void InternalSubscribeCallback(FString Channel, FString Message);

	// For a timer calculation.
	float timerLastTime = 0.0f;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
