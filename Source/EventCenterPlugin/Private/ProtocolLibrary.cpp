#include "ProtocolLibrary.h"

FTtsRequest UProtocolLibrary::DecodeTtsPayload(const FString& payload)
{
	FTtsRequest request = FTtsRequest();

	request.Username = FString(TEXT("user"));
	request.VoiceName = FString(TEXT("sonic"));
	request.Text = FString(TEXT("gotta go fast"));

	return request;
}

/*void UProtocolLibrary::DecodeTtsPayload()
{
}*/
