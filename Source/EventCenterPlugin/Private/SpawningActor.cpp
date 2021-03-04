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
	float x = FMath::RandRange(-4000.0f, 4000.0f);
	float y = FMath::RandRange(-4000.0f, 4000.0f);
	float z = FMath::RandRange(3000.0f, 10000.0f);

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
	spawnedActor->StartDestroyTimer(100.0);

	return spawnedActor;
}

ASpawnableStaticMeshActor* ASpawningActor::SpawnStaticMeshActor()
{
	// Spawn actor
	// TODO(bt): This will memory leak.
	ASpawnableStaticMeshActor* spawnedActor = (ASpawnableStaticMeshActor*)GetWorld()->SpawnActor(ASpawnableStaticMeshActor::StaticClass());

	// Get player location
	FVector playerLocation = GetWorld()->GetFirstPlayerController()->GetPawn()->GetActorLocation();


	// Teleport actor randomly
	// TODO(bt): Put this in front of the camera, or on the (camera -> player) arc!
	float x = FMath::RandRange(-4000.0f, 4000.0f);
	float y = FMath::RandRange(-4000.0f, 4000.0f);
	float z = FMath::RandRange(3000.0f, 10000.0f);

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
	spawnedActor->StartDestroyTimer(100.0);

	return spawnedActor;
}

ASpawnableSkeletalMeshActor* ASpawningActor::SpawnSkeletalMeshActor()
{
	FActorSpawnParameters actorSpawnParams;
	actorSpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	// Spawn actor
	// TODO(bt): This will memory leak.
	//ASpawnableSkeletalMeshActor* spawnedActor = 
	//	(ASpawnableSkeletalMeshActor*)GetWorld()->SpawnActor(ASpawnableSkeletalMeshActor::StaticClass());

	// Get player location
	FVector playerLocation = GetWorld()->GetFirstPlayerController()->GetPawn()->GetActorLocation();

	// Teleport actor randomly
	// TODO(bt): Put this in front of the camera, or on the (camera -> player) arc!
	float x = FMath::RandRange(-4000.0f, 4000.0f);
	float y = FMath::RandRange(-4000.0f, 4000.0f);
	float z = FMath::RandRange(3000.0f, 10000.0f);

	FVector location(
		playerLocation.X + x, 
		playerLocation.Y + y, 
		playerLocation.Z + z
	);

	FRotator rotation;
	/*spawnedActor->SetActorLocationAndRotation(
		location, 
		rotation, 
		false, 
		0, 
		ETeleportType::ResetPhysics
	);*/

	ASpawnableSkeletalMeshActor* spawnedActor = 
		(ASpawnableSkeletalMeshActor*)GetWorld()->SpawnActor(
			ASpawnableSkeletalMeshActor::StaticClass(),
			&location,
			&rotation,
			actorSpawnParams
		);

	// We don't want to keep the actor around indefinitely since they may pile up unused.
	// Optionally, we could maintain a queue and cull the oldest actors.
	spawnedActor->StartDestroyTimer(100.0);

	return spawnedActor;
}

void ASpawningActor::SpawnCallback(FString Channel, FString Message)
{
	UE_LOG(EventSourceLog, Log, TEXT("SpawnCallback()"));

	Spawn();
}

