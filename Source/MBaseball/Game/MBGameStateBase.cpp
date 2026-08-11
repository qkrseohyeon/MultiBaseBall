// MBGameStateBase.cpp


#include "MBGameStateBase.h"

#include "Kismet/GameplayStatics.h"
#include "Player/MBPlayerController.h"

void AMBGameStateBase::MulticastRPCBroadcastLoginMessage_Implementation(const FString& InNameString)
{
	if (HasAuthority() == false)
	{
		APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
		if (IsValid(PC) == true)
		{
			AMBPlayerController* MBPC = Cast<AMBPlayerController>(PC);
			if (IsValid(MBPC) == true)
			{
				FString NotificationString = InNameString + TEXT(" has joined the game.");
				MBPC->PrintChatMessageString(NotificationString);
			}
		}
	}
}
