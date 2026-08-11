// MBGameModeBase.cpp


#include "Game/MBGameModeBase.h"
#include "MBGameStateBase.h"
#include "Player/MBPlayerController.h"
#include "EngineUtils.h"
#include "Player/MBPlayerState.h"

void AMBGameModeBase::OnPostLogin(AController* NewPlayer)
{
	Super::OnPostLogin(NewPlayer);

	// ACXGameStateBase* CXGameStateBase =  GetGameState<ACXGameStateBase>();
	// if (IsValid(CXGameStateBase) == true)
	// {
	// 	CXGameStateBase->MulticastRPCBroadcastLoginMessage(TEXT("XXXXXXX"));
	// }
	//
	// ACXPlayerController* CXPlayerController = Cast<ACXPlayerController>(NewPlayer);
	// if (IsValid(CXPlayerController) == true)
	// {
	// 	AllPlayerControllers.Add(CXPlayerController);
	// }

	AMBPlayerController* MBPlayerController = Cast<AMBPlayerController>(NewPlayer);
	if (IsValid(MBPlayerController) == true)
	{
		MBPlayerController->NotificationText = FText::FromString(TEXT("Connected to the game server."));
		AllPlayerControllers.Add(MBPlayerController);

		AMBPlayerState* MBPS = MBPlayerController->GetPlayerState<AMBPlayerState>();
		if (IsValid(MBPS) == true)
		{
			MBPS->PlayerNameString = TEXT("Player") + FString::FromInt(AllPlayerControllers.Num());
		}

		AMBGameStateBase* MBGameStateBase =  GetGameState<AMBGameStateBase>();
		if (IsValid(MBGameStateBase) == true)
		{
			MBGameStateBase->MulticastRPCBroadcastLoginMessage(MBPS->PlayerNameString);
		}
	}
}

void AMBGameModeBase::BeginPlay()
{
	Super::BeginPlay();

	SecretNumberString = TEXT("386");
	//SecretNumberString = GenerateSecretNumber();
}

FString AMBGameModeBase::GenerateSecretNumber()
{
	TArray<int32> Numbers;
	for (int32 i = 1; i <= 9; ++i)
	{
		Numbers.Add(i);
	}

	FMath::RandInit(FDateTime::Now().GetTicks());
	Numbers = Numbers.FilterByPredicate([](int32 Num) { return Num > 0; });
	
	FString Result;
	for (int32 i = 0; i < 3; ++i)
	{
		int32 Index = FMath::RandRange(0, Numbers.Num() - 1);
		Result.Append(FString::FromInt(Numbers[Index]));
		Numbers.RemoveAt(Index);
	}

	return Result;
}

bool AMBGameModeBase::IsGuessNumberString(const FString& InNumberString)
{
	bool bCanPlay = false;

	do {

		// 1. 3자리 숫자인가?
		if (InNumberString.Len() != 3)
		{
			break;
		}

		// 2. 문자가 포함되지 않았는가? (숫자만 있는가, 0 제외)
		bool bIsValidDigits = true;
		for (TCHAR C : InNumberString)
		{
			if (FChar::IsDigit(C) == false || C == '0')
			{
				bIsValidDigits = false;
				break;
			}
		}

		if (bIsValidDigits == false)
		{
			break;
		}

		// 3. 중복되는 숫자가 있는가?
		TSet<TCHAR> UniqueDigits;
		for (TCHAR C : InNumberString)
		{
			UniqueDigits.Add(C);
		}

		if (UniqueDigits.Num() != InNumberString.Len())
		{
			break;
		}

		bCanPlay = true;

	} while (false);	

	return bCanPlay;
}

FString AMBGameModeBase::JudgeResult(const FString& InSecretNumberString, const FString& InGuessNumberString)
{
	int32 StrikeCount = 0, BallCount = 0;

	for (int32 i = 0; i < 3; ++i)
	{
		if (InSecretNumberString[i] == InGuessNumberString[i])
		{
			StrikeCount++;
		}
		else 
		{
			FString PlayerGuessChar = FString::Printf(TEXT("%c"), InGuessNumberString[i]);
			if (InSecretNumberString.Contains(PlayerGuessChar))
			{
				BallCount++;				
			}
		}
	}

	if (StrikeCount == 0 && BallCount == 0)
	{
		return TEXT("OUT");
	}

	return FString::Printf(TEXT("%dS%dB"), StrikeCount, BallCount);
}

void AMBGameModeBase::PrintChatMessageString(AMBPlayerController* InChattingPlayerController, const FString& InChatMessageString)
{
	AMBPlayerState* ChattingPS = InChattingPlayerController->GetPlayerState<AMBPlayerState>();
	if (IsValid(ChattingPS) == true && ChattingPS->CurrentGuessCount >= ChattingPS->MaxGuessCount)
	{
		InChattingPlayerController->ClientRPCPrintChatMessageString(TEXT("이미 기회를 모두 사용했습니다."));
		return;
	}
	

	int Index = InChatMessageString.Len() - 3;
	FString GuessNumberString = InChatMessageString.RightChop(Index);

	if (IsGuessNumberString(GuessNumberString) == true)
	{
		FString JudgeResultString = JudgeResult(SecretNumberString, GuessNumberString);
		IncreaseGuessCount(InChattingPlayerController);  
		
		FString DisplayMessageString = IsValid(ChattingPS)
			? ChattingPS->GetPlayerInfoString() + TEXT(": ") + InChatMessageString
			: InChatMessageString;

		for (TActorIterator<AMBPlayerController> It(GetWorld()); It; ++It)
		{
			AMBPlayerController* MBPlayerController = *It;
			if (IsValid(MBPlayerController) == true)
			{
				FString CombinedMessageString = DisplayMessageString + TEXT(" -> ") + JudgeResultString;
				MBPlayerController->ClientRPCPrintChatMessageString(CombinedMessageString);
			}
		}

		int32 StrikeCount = FCString::Atoi(*JudgeResultString.Left(1));
		JudgeGame(InChattingPlayerController, StrikeCount);
	}
	else
	{
		if (IsValid(InChattingPlayerController) == true)
		{
			InChattingPlayerController->ClientRPCPrintChatMessageString(TEXT("다시 입력하세요"));
		}
	}
}

void AMBGameModeBase::IncreaseGuessCount(AMBPlayerController* InChattingPlayerController)
{
	AMBPlayerState* MBPS = InChattingPlayerController->GetPlayerState<AMBPlayerState>();
	if (IsValid(MBPS) == true)
	{
		MBPS->CurrentGuessCount++;
	}
}

void AMBGameModeBase::ResetGame()
{
	SecretNumberString = GenerateSecretNumber();

	for (const auto& MBPlayerController : AllPlayerControllers)
	{
		AMBPlayerState* MBPS = MBPlayerController->GetPlayerState<AMBPlayerState>();
		if (IsValid(MBPS) == true)
		{
			MBPS->CurrentGuessCount = 0;
		}
	}
}

void AMBGameModeBase::JudgeGame(AMBPlayerController* InChattingPlayerController, int InStrikeCount)
{
	if (3 == InStrikeCount)
	{
		AMBPlayerState* MBPS = InChattingPlayerController->GetPlayerState<AMBPlayerState>();
		if (IsValid(MBPS) == true)
		{
			FString CombinedMessageString = MBPS->PlayerNameString + TEXT(" has won the game.");
			for (const auto& MBPlayerController : AllPlayerControllers)
			{
				if (IsValid(MBPlayerController) == true)
				{
					MBPlayerController->NotificationText = FText::FromString(CombinedMessageString);
				}
			}
		}
		ResetGame();
	}
	else
	{
		bool bIsDraw = true;
		for (const auto& MBPlayerController : AllPlayerControllers)
		{
			AMBPlayerState* MBPS = IsValid(MBPlayerController) ? MBPlayerController->GetPlayerState<AMBPlayerState>() : nullptr;
			if (IsValid(MBPS) == true)
			{
				if (MBPS->CurrentGuessCount < MBPS->MaxGuessCount)
				{
					bIsDraw = false;
					break;
				}
			}
		}

		if (bIsDraw == true)
		{
			for (const auto& MBPlayerController : AllPlayerControllers)
			{
				if (IsValid(MBPlayerController) == true)
				{
					MBPlayerController->NotificationText = FText::FromString(TEXT("Draw..."));
				}
			}
			ResetGame();
		}
	}
}

