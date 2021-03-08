#include "ProtocolLibrary.h"

FTtsRequest UProtocolLibrary::DecodeTtsPayload(const FString& payload)
{
	FString input = payload;

	FString username = TEXT("");
	FString voiceName = TEXT("");
	FString text = TEXT("");

	FString Left, Right;

	if (input.Split(TEXT("|"), &Left, &input)) {
		username = Left;

		if (input.Split(TEXT("|"), &Left, &Right)) {
			voiceName = Left;
			text = Right;
		}
	}

	FTtsRequest request = FTtsRequest();
	request.Username = username;
	request.VoiceName = voiceName;
	request.Text = text;

	return request;
}

/*void UProtocolLibrary::DecodeTtsPayload()
{
}*/
