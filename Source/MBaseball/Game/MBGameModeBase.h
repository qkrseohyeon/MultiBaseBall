//MBGameModeBase.h

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "MBGameModeBase.generated.h"

class AMBPlayerController;
/**
 * 
 */
UCLASS()
class MBASEBALL_API AMBGameModeBase : public AGameModeBase
{
	GENERATED_BODY()
public:
	virtual void OnPostLogin(AController* NewPlayer) override;	
	FString GenerateSecretNumber();
	bool IsGuessNumberString(const FString& InNumberString);
	FString JudgeResult(const FString& InSecretNumberString, const FString& InGuessNumberString);
	virtual void BeginPlay() override;
	void PrintChatMessageString(AMBPlayerController* InChattingPlayerController, const FString& InChatMessageString);
	void IncreaseGuessCount(AMBPlayerController* InChattingPlayerController);
	void ResetGame();
	void JudgeGame(AMBPlayerController* InChattingPlayerController, int InStrikeCount);
	
protected:
	FString SecretNumberString;
	TArray<TObjectPtr<AMBPlayerController>> AllPlayerControllers;
	
};
