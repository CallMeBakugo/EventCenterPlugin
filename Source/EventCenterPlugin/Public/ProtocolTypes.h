#pragma once

// Unreal Core
#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"

#include "ProtocolTypes.generated.h"

/*UCLASS()
class EVENTCENTERPLUGIN_API UTtsRequest : public UObject {
	GENERATED_BODY()

public:
	inline UTtsRequest() {
	}

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	FString Username;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	FString VoiceName;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	FString Text;
};*/

USTRUCT(BlueprintType)
struct EVENTCENTERPLUGIN_API FTtsRequest {
	GENERATED_BODY()

public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	FString Username;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	FString VoiceName;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	FString Text;
};

