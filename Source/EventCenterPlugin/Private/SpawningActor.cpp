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

ASpawnableActor* ASpawningActor::Spawn()
{
	// Spawn actor
	// TODO(bt): This will memory leak.
	ASpawnableActor* spawnedActor = (ASpawnableActor*)GetWorld()->SpawnActor(ASpawnableActor::StaticClass());

	// Get player location
	FVector playerLocation = GetWorld()->GetFirstPlayerController()->GetPawn()->GetActorLocation();


	// Teleport actor randomly
	// TODO(bt): Put this in front of the camera, or on the (camera -> player) arc!
	float x = FMath::RandRange(-100.0f, 100.0f);
	float y = FMath::RandRange(-100.0f, 100.0f);
	float z = FMath::RandRange(-100.0f, 100.0f);

	FVector location(
		playerLocation.X + x, 
		playerLocation.Y + y, 
		playerLocation.Z + z
	);

	FRotator rotation;
	spawnedActor->SetActorLocationAndRotation(
		location, 
		rotation, 
		false, 
		0, 
		ETeleportType::ResetPhysics
	);

	// We don't want to keep the actor around indefinitely since they may pile up unused.
	// Optionally, we could maintain a queue and cull the oldest actors.
	spawnedActor->StartDestroyTimer(10.0);

	return spawnedActor;
}

void ASpawningActor::SpawnCallback(FString Channel, FString Message)
{
	UE_LOG(EventSourceLog, Log, TEXT("SpawnCallback()"));

	Spawn();
}

