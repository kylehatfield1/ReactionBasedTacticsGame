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

	EnsureTurnManager();

	for (APawn* Pawn : TActorRange<APawn>(GetWorld()))
	{
		if (Pawn->GetClass()->ImplementsInterface(UTurnParticipant::StaticClass()))
		{
			TScriptInterface<ITurnParticipant> ParticipantRef;
			ParticipantRef.SetObject(Pawn);
			ParticipantRef.SetInterface(Cast<ITurnParticipant>(Pawn));
			TurnManager->AddParticipant(ParticipantRef);
			UE_LOG(LogTemp, Warning, TEXT("Participant Successfuly Added."));
		}
	}


	TurnManager->NextTurn();
}

void AReactionBasedTacticsGameMode::EnsureTurnManager()
{
	if (!TurnManager)
	{
		TurnManager = NewObject<UTurnManager>(this);
		TurnManager->OnTurnStarted.AddDynamic(this, &AReactionBasedTacticsGameMode::HandleTurnStarted);

	}
}

void AReactionBasedTacticsGameMode::PostLogin(APlayerController* NewPlayer)
{
	Super::PostLogin(NewPlayer);

	EnsureTurnManager();

	if (APawn* Pawn = NewPlayer->GetPawn())
	{
		if (Pawn->GetClass()->ImplementsInterface(UTurnParticipant::StaticClass()))
		{
			TScriptInterface<ITurnParticipant> ParticipantRef;
			ParticipantRef.SetObject(Pawn);
			ParticipantRef.SetInterface(Cast<ITurnParticipant>(Pawn));
			TurnManager->AddParticipant(ParticipantRef);
		}
	}
	else
	{
		NewPlayer->GetOnNewPawnNotifier().AddUObject(this, &ThisClass::HandlePlayerPawnChanged);
	}

	if (TurnManager && TurnManager->GetCurrentIndex() == INDEX_NONE && TurnManager->GetNumParticipants() > 0)
	{
		TurnManager->NextTurn();
	}
}

void AReactionBasedTacticsGameMode::HandlePlayerPawnChanged(APawn* NewPawn)
{
	if (!HasAuthority() || !NewPawn) return;

	EnsureTurnManager();

	if (NewPawn->GetClass()->ImplementsInterface(UTurnParticipant::StaticClass()))
	{
		TScriptInterface<ITurnParticipant> ParticipantRef;
		ParticipantRef.SetObject(NewPawn);
		ParticipantRef.SetInterface(Cast<ITurnParticipant>(NewPawn));
		TurnManager->AddParticipant(ParticipantRef);

		if (TurnManager->GetCurrentIndex() == INDEX_NONE && TurnManager->GetNumParticipants() > 0)
		{
			TurnManager->NextTurn();
		}
	}
}

void AReactionBasedTacticsGameMode::Logout(AController* Exiting)
{
	Super::Logout(Exiting);

	if (APawn* Pawn = Exiting ? Exiting->GetPawn() : nullptr)
	{
		if (Pawn->GetClass()->ImplementsInterface(UTurnParticipant::StaticClass()))
		{
			TScriptInterface<ITurnParticipant> ParticipantRef;
			ParticipantRef.SetObject(Pawn);
			ParticipantRef.SetInterface(Cast<ITurnParticipant>(Pawn));
			TurnManager->RemoveParticipant(ParticipantRef);
		}
	}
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