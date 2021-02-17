#pragma once

// Unreal Core
#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"

// EventCenterPlugin
#include "SpawnableActor.generated.h"

DECLARE_LOG_CATEGORY_EXTERN(SpawnableActorLog, Log, All);

// NB(bt): "Blueprintable" seems to remove the ability to add BP event nodes.
UCLASS()
class EVENTCENTERPLUGIN_API ASpawnableActor : public AActor
{
	GENERATED_BODY()

public:

	ASpawnableActor();
	~ASpawnableActor();

	void SetMesh();

	/** Mesh to use */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SpawnableActor", meta = (AllowPrivateAccess = "true"))
		class UStaticMeshComponent* BaseMeshComponent;

	/** Mesh to use */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SpawnableActor", meta = (AllowPrivateAccess = "true"))
		class UStaticMesh* BaseMesh;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	virtual void BeginDestroy() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
};
