#include "SpawnableSkeletalMeshActor.h"

#include "UObject/Object.h"
#include "Engine/EngineTypes.h"


DEFINE_LOG_CATEGORY(SpawnableSkeletalMeshActorLog);

ASpawnableSkeletalMeshActor::ASpawnableSkeletalMeshActor()
{
	UE_LOG(SpawnableSkeletalMeshActorLog, Log, TEXT("CTORz"));

	// Set this actor to call Tick() every frame. 
	// You can turn this off to improve performance if you don't need it.
    PrimaryActorTick.bCanEverTick = true;

    BaseMeshComponent = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("BaseMesh"));
	RootComponent = BaseMeshComponent;
    BaseMeshComponent->SetupAttachment(RootComponent);
}

ASpawnableSkeletalMeshActor::~ASpawnableSkeletalMeshActor() {
}

void ASpawnableSkeletalMeshActor::SetSpawnableSkeletalMesh(USkeletalMesh* skeletalMesh) 
{
	UE_LOG(SpawnableSkeletalMeshActorLog, Log, TEXT("SetSpawnableSkeletalMesh()z"));

	BaseMesh = skeletalMesh;

    BaseMeshComponent->SetSkeletalMesh(BaseMesh);

	BaseMeshComponent->SetCollisionObjectType(ECollisionChannel::ECC_PhysicsBody);
	BaseMeshComponent->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	BaseMeshComponent->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Block);

	BaseMeshComponent->SetSimulatePhysics(true);



	//BaseMeshComponent->SetAllBodiesCollisionObjectType(ECollisionChannel::ECC_PhysicsBody);
	
	//BaseMeshComponent->SetCollisionResponseToChannel(ECollisionChannel::ECC_Pawn, ECollisionResponse::ECR_Block);
	//BaseMeshComponent->SetUseCCD(true);
	//BaseMeshComponent->SetEnableGravity(true);
	//BaseMeshComponent->SetSimulatePhysics(true);

	//SetActorEnableCollision(true);
	
	//BaseMeshComponent->SetCollisionProfileName("Custom...", true);
	
	//BaseMeshComponent->SetCollisionObjectType(ECollisionChannel::ECC_Pawn);
	//BaseMeshComponent->SetAllBodiesCollisionObjectType(ECollisionChannel::ECC_Pawn);

	//BaseMeshComponent->SetCollisionResponseToAllChannels(ECR_Block);
	//BaseMeshComponent->SetCollisionResponseToChannel(ECollisionChannel::ECC_WorldStatic, ECollisionResponse::ECR_Block);

	//BaseMeshComponent->SetAllBodiesSimulatePhysics(true);
    //BaseMeshComponent->UpdateCollisionProfile();
    //BaseMeshComponent->UpdatePhysicsToRBChannels();
}

