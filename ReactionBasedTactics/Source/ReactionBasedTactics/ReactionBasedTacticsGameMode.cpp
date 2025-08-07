// Copyright Epic Games, Inc. All Rights Reserved.

#include "ReactionBasedTacticsGameMode.h"
#include "Managers/TurnManager.h"
#include "Interfaces/TurnParticipant.h"
#include "GameStates/RBTGameState.h"
#include "EngineUtils.h"
#include "GameFramework/Pawn.h"

AReactionBasedTacticsGameMode::AReactionBasedTacticsGameMode()
{
	// stub
}

void AReactionBasedTacticsGameMode::BeginPlay()
{
	Super::BeginPlay();

	GameStateClass = ARBTGameState::StaticClass();

	TurnManager = NewObject<UTurnManager>(this);
	TurnManager->OnTurnStarted.AddDynamic(this, &AReactionBasedTacticsGameMode::HandleTurnStarted);

	for (APawn* Pawn : TActorRange<APawn>(GetWorld()))
	{
		if (Pawn->GetClass()->ImplementsInterface(UTurnParticipant::StaticClass()))
		{
			TurnManager->AddParticipant(TScriptInterface<ITurnParticipant>(Pawn));
			UE_LOG(LogTemp, Warning, TEXT("Participant Successfuly Added."));
		}
	}

	TurnManager->NextTurn();
}

void AReactionBasedTacticsGameMode::HandleTurnStarted(UObject* ParticipantObject)
{
	if (ARBTGameState* GS = GetGameState<ARBTGameState>())
	{
		if (AActor* Actor = Cast<AActor>(ParticipantObject))
		{
			GS->CurrentTurnParticipant = Actor;
		}
	}
}