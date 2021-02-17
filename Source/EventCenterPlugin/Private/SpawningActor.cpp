#include "SpawningActor.h"

#include "SpawnableActor.h"

#include "Engine/World.h"
#include "UObject/Object.h"
#include "Math/UnrealMathUtility.h"


DEFINE_LOG_CATEGORY(SpawningActorLog);

ASpawningActor::ASpawningActor()
{
	UE_LOG(EventSourceLog, Log, TEXT("CTOR()"));

	// Set this actor to call Tick() every frame. 
	// You can turn this off to improve performance if you don't need it.
    PrimaryActorTick.bCanEverTick = true;
}

ASpawningActor::~ASpawningActor()
{
}

void ASpawningActor::BeginPlay()
{
	Super::BeginPlay();
}

void ASpawningActor::BeginDestroy()
{
	Super::BeginDestroy();
}

void ASpawningActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ASpawningActor::Spawn()
{
	float x = FMath::RandRange(-1000.0f, 1000.0f);
	float y = FMath::RandRange(-1000.0f, 1000.0f);
	float z = FMath::RandRange(-1000.0f, 1000.0f);

	FVector location(x, y, z);
	FRotator rotation;

	/*ASpawnableActor* spawnedActor = (ASpawnableActor*)GetWorld()->SpawnActor(
		ASpawnableActor::StaticClass(), 
		NAME_None, 
		&location, 
		&rotation,
		nullptr, // ??
		false, // bNoCollisionFail
		false, // ??
		nullptr, // owner
		nullptr // instigator
	);*/

	// TODO(bt): This will memory leak.
	ASpawnableActor* spawnedActor = (ASpawnableActor*)GetWorld()->SpawnActor(ASpawnableActor::StaticClass());
	spawnedActor->SetActorLocationAndRotation(location, rotation, false, 0, ETeleportType::ResetPhysics);

	spawnedActor->StartDestroyTimer(10.0);
}

