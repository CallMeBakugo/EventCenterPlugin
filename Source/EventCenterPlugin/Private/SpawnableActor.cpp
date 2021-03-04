#include "SpawnableActor.h"

#include "UObject/Object.h"

DEFINE_LOG_CATEGORY(SpawnableActorLog);

ASpawnableActor::ASpawnableActor()
{
	UE_LOG(SpawnableActorLog, Log, TEXT("CTOR()"));

	// Set this actor to call Tick() every frame. 
	// You can turn this off to improve performance if you don't need it.
    PrimaryActorTick.bCanEverTick = true;

    /*
	// Attach a mesh to the object.
	static ConstructorHelpers::FObjectFinder<UStaticMesh> BaseMeshAsset(TEXT("StaticMesh'/Game/StarterContent/Props/MaterialSphere.MaterialSphere'"));

    BaseMesh = BaseMeshAsset.Object;

    BaseMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BaseMesh"));
    BaseMeshComponent->SetupAttachment(RootComponent);

    BaseMeshComponent->SetStaticMesh(BaseMesh);

	BaseMeshComponent->SetSimulatePhysics(true);
	*/

	// NB: Only valid to call in the CTOR.
    //BaseMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BaseMesh"));
    //BaseMeshComponent->SetupAttachment(RootComponent);

	// Attach a mesh to the object to try to turn on physics.
	// Maybe not necessary...
	//static ConstructorHelpers::FObjectFinder<UStaticMesh> BaseMeshAsset(TEXT("StaticMesh'/Game/StarterContent/Props/MaterialSphere.MaterialSphere'"));
    //BaseMeshComponent->SetStaticMesh(BaseMeshAsset.Object);
	//BaseMeshComponent->SetSimulatePhysics(true);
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

// TODO: This doesn't work outside of constructor
/*void ASpawnableActor::SetMeshByString(const FString& meshName) 
{
	// Attach a mesh to the object.
	// eg. TEXT("StaticMesh'/Game/StarterContent/Props/MaterialSphere.MaterialSphere'")
    static ConstructorHelpers::FObjectFinder<UStaticMesh> BaseMeshAsset(*meshName);

    BaseMesh = BaseMeshAsset.Object;

    BaseMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BaseMesh"));

    BaseMeshComponent->SetStaticMesh(BaseMesh);

	BaseMeshComponent->SetSimulatePhysics(true);
}*/

// Works!!
/*void ASpawnableActor::SetMesh(UStaticMesh* staticMesh) 
{
	BaseMesh = staticMesh;
    BaseMeshComponent->SetStaticMesh(BaseMesh);
	BaseMeshComponent->SetSimulatePhysics(true);
	BaseMeshComponent->UpdateCollisionFromStaticMesh();
}*/

void ASpawnableActor::StartDestroyTimer(float seconds)
{
	GetWorldTimerManager().SetTimer(DestroyTimer, this, &ASpawnableActor::InvokeDestroy, seconds);
}

void ASpawnableActor::InvokeDestroy()
{
	Destroy();
}
