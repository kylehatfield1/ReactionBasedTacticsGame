// Fill out your copyright notice in the Description page of Project Settings.


#include "Managers/TurnManager.h"

void UTurnManager::AddParticipant(TScriptInterface<ITurnParticipant> Participant)
{
	if (Participant)
	{
		Participants.AddUnique(Participant);
	}
}

void UTurnManager::NextTurn()
{
	if (CurrentIndex != INDEX_NONE)
	{
		EndCurrentTurn();
	}

	if (Participants.Num() > 0)
	{
		CurrentIndex = (CurrentIndex + 1) % Participants.Num();

		TScriptInterface<ITurnParticipant> Next = Participants[CurrentIndex];
		if (UObject* Obj = Next.GetObject())
		{
			OnTurnStarted.Broadcast(Obj);
			Next->BeginTurn();
		}
	}
}

void UTurnManager::EndCurrentTurn()
{
	if (CurrentIndex == INDEX_NONE || !Participants.IsValidIndex(CurrentIndex))
	{
		return;
	}

	TScriptInterface<ITurnParticipant> Curr = Participants[CurrentIndex];
	if (UObject* Obj = Curr.GetObject())
	{
		Curr->EndTurn();
		OnTurnEnded.Broadcast(Obj);
	}
}
