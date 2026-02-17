// Copyright Epic Games, Inc. All Rights Reserved.

#include "TDW_GASTestGameMode.h"
#include "TDW_GASTestPlayerController.h"
#include "TDW_GASTestCharacter.h"
#include "UObject/ConstructorHelpers.h"

ATDW_GASTestGameMode::ATDW_GASTestGameMode()
{
	// use our custom PlayerController class
	PlayerControllerClass = ATDW_GASTestPlayerController::StaticClass();

	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/TopDown/Blueprints/BP_TopDownCharacter"));
	if (PlayerPawnBPClass.Class != nullptr)
	{
		DefaultPawnClass = PlayerPawnBPClass.Class;
	}

	// set default controller to our Blueprinted controller
	static ConstructorHelpers::FClassFinder<APlayerController> PlayerControllerBPClass(TEXT("/Game/TopDown/Blueprints/BP_TopDownPlayerController"));
	if(PlayerControllerBPClass.Class != NULL)
	{
		PlayerControllerClass = PlayerControllerBPClass.Class;
	}
}