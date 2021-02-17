#include "SpawnableActor.h"

#include "UObject/Object.h"

DEFINE_LOG_CATEGORY(SpawnableActorLog);

ASpawnableActor::ASpawnableActor()
{
	UE_LOG(EventSourceLog, Log, TEXT("CTOR()"));

	// Set this actor to call Tick() every frame. 
	// You can turn this off to improve performance if you don't need it.
    PrimaryActorTick.bCanEverTick = true;

    static ConstructorHelpers::FObjectFinder<UStaticMesh> BaseMeshAsset(TEXT("StaticMesh'/Game/StarterContent/Props/MaterialSphere.MaterialSphere'"));
    //static ConstructorHelpers::FObjectFinder<UStaticMesh> BaseMeshAsset(TEXT("StaticMesh'/Game/StarterContent/Props/MaterialSphere.uasset'"));
    //UStaticMesh* Asset = BaseMeshAsset.Object;
    BaseMesh = BaseMeshAsset.Object;


    BaseMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BaseMesh"));
    BaseMeshComponent->SetupAttachment(RootComponent);

    BaseMeshComponent->SetStaticMesh(BaseMesh);
}

ASpawnableActor::~ASpawnableActor()
{
}

void ASpawnableActor::BeginPlay()
{
	Super::BeginPlay();
}

void ASpawnableActor::BeginDestroy()
{
	Super::BeginDestroy();
}

void ASpawnableActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}


void ASpawnableActor::SetMesh()
{
    // NB: Everything below segfaults
    //BaseMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BaseMesh"));
    //BaseMesh->SetupAttachment(RootComponent);

    /*
    static ConstructorHelpers::FObjectFinder<UStaticMesh> BaseMeshAsset(TEXT("StaticMesh'/Game/StarterContent/Props/MaterialSphere.MaterialSphere'"));
    if (BaseMeshAsset.Object)
    {
        BaseMesh->SetStaticMesh(BaseMeshAsset.Object);
    }*/
}
