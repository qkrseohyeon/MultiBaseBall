#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "MBGameStateBase.generated.h"

/**
 * 
 */
UCLASS()
class MBASEBALL_API AMBGameStateBase : public AGameStateBase
{
	GENERATED_BODY()

public:
	UFUNCTION(NetMulticast, Reliable)
	void MulticastRPCBroadcastLoginMessage(const FString& InNameString = FString(TEXT("XXXXXXX")));
	
};
