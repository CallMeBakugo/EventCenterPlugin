#pragma once

// Unreal Core
#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"

// EventCenterPlugin
#include "SpawnableActor.h"
#include "SpawnableSkeletalMeshActor.h"
#include "SpawnableStaticMeshActor.h"
#include "SpawningActor.generated.h"

DECLARE_LOG_CATEGORY_EXTERN(SpawningActorLog, Log, All);

// NB(bt): "Blueprintable" seems to remove the ability to add BP event nodes.
UCLASS()
class EVENTCENTERPLUGIN_API ASpawningActor : public AActor
{
	GENERATED_BODY()

public:

	ASpawningActor();
	~ASpawningActor();

	/** Create actor. */
	UFUNCTION(BlueprintCallable, Category = "SpawningActor")
	ASpawnableActor* Spawn();

	/** Create actor. */
	UFUNCTION(BlueprintCallable, Category = "SpawningActor")
	ASpawnableStaticMeshActor* SpawnStaticMeshActor();

	/** Create actor. */
	UFUNCTION(BlueprintCallable, Category = "SpawningActor")
	ASpawnableSkeletalMeshActor* SpawnSkeletalMeshActor();

	/** Create actor with delegation callback. */
	UFUNCTION(BlueprintCallable, Category = "SpawningActor")
	void SpawnCallback(FString Channel, FString Message);

	/** Mesh to use */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SpawningActor", meta = (AllowPrivateAccess = "true"))
	class UStaticMeshComponent* BaseMesh;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	virtual void BeginDestroy() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
};
