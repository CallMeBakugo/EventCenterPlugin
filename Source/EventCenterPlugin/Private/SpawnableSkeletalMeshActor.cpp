#include "SpawnableSkeletalMeshActor.h"

#include "UObject/Object.h"
#include "Engine/EngineTypes.h"


DEFINE_LOG_CATEGORY(SpawnableSkeletalMeshActorLog);

ASpawnableSkeletalMeshActor::ASpawnableSkeletalMeshActor()
{
	// Set this actor to call Tick() every frame. 
	// You can turn this off to improve performance if you don't need it.
    PrimaryActorTick.bCanEverTick = true;

    BaseMeshComponent = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("BaseMesh"));
    BaseMeshComponent->SetupAttachment(RootComponent);
}

ASpawnableSkeletalMeshActor::~ASpawnableSkeletalMeshActor() {
}

void ASpawnableSkeletalMeshActor::SetSpawnableSkeletalMesh(USkeletalMesh* skeletalMesh) 
{
	BaseMesh = skeletalMesh;
    BaseMeshComponent->SetSkeletalMesh(BaseMesh);
	BaseMeshComponent->SetSimulatePhysics(true);
	BaseMeshComponent->SetAllBodiesCollisionObjectType(ECollisionChannel::ECC_PhysicsBody);
}

