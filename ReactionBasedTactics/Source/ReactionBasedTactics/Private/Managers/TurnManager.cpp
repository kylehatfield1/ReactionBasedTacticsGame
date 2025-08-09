// Fill out your copyright notice in the Description page of Project Settings.


#include "Managers/TurnManager.h"

void UTurnManager::AddParticipant(TScriptInterface<ITurnParticipant> Participant)
{
	UObject* Obj = Participant.GetObject();
	ITurnParticipant* Iface = Participant.GetInterface();

	if (!Obj) return;

	if (!Iface)
	{
		Iface = Cast<ITurnParticipant>(Obj);
		if (!Iface) return;
		Participant.SetObject(Obj);
		Participant.SetInterface(Iface);
	}

	const bool balreadyAdded = Participants.ContainsByPredicate(
		[Obj](const TScriptInterface<ITurnParticipant>& E)
		{
			return E.GetObject() == Obj;
		}
	);

	if (!balreadyAdded)
	{
		Participants.Add(Participant);
	}
}

void UTurnManager::RemoveParticipant(TScriptInterface<ITurnParticipant> Participant)
{
	UObject* Obj = Participant.GetObject();
	if (!Obj) return;

	const int32 Index = Participants.IndexOfByPredicate(
		[Obj](const TScriptInterface<ITurnParticipant>& E)
		{
			return E.GetObject() == Obj;
		}
	);

	if (Index != INDEX_NONE)
	{
		const bool bRemovingCurrent = (Index == CurrentIndex);
		Participants.RemoveAt(Index);

		if (Participants.Num() == 0)
		{
			CurrentIndex = INDEX_NONE;
			return;
		}

		if (bRemovingCurrent)
		{
			EndCurrentTurn();
			CurrentIndex = INDEX_NONE;
			NextTurn();
		}
		else if (Index < CurrentIndex)
		{
			--CurrentIndex;
		}
	}
}

UObject* UTurnManager::GetCurrentParticipantObject() const
{
	if (Participants.IsValidIndex(CurrentIndex))
	{
		return Participants[CurrentIndex].GetObject();
	}
	else
	{
		return nullptr;
	}
}

void UTurnManager::NextTurn()
{
	UE_LOG(LogTemp, Warning, TEXT("TM Participants.Num() = %i"), Participants.Num())
	if (Participants.Num() == 0)
	{
		CurrentIndex = INDEX_NONE;
		return;
	}

	if (CurrentIndex != INDEX_NONE && Participants.IsValidIndex(CurrentIndex))
	{
		EndCurrentTurn();
	}

	CurrentIndex = (CurrentIndex == INDEX_NONE) ? 0 : (CurrentIndex + 1) % Participants.Num();

	TScriptInterface<ITurnParticipant> Next = Participants[CurrentIndex];
	if (UObject* Obj = Next.GetObject())
	{
		OnTurnStarted.Broadcast(Obj);
		Next->BeginTurn();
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
