// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "Interfaces/TurnParticipant.h"
#include "TurnManager.generated.h"

// Delegate to notify listeners which participant’s turn started/ended
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTurnEvent, UObject*, Participant);

/**
 * Server-only turn-cycle controller.
 */
UCLASS(Blueprintable)
class REACTIONBASEDTACTICS_API UTurnManager : public UObject
{
	GENERATED_BODY()

public:
	UObject* GetCurrentParticipantObject() const;

	UFUNCTION(BlueprintCallable, Category = "Turn")
	void AddParticipant(TScriptInterface<ITurnParticipant> Participant);

	void RemoveParticipant(TScriptInterface<ITurnParticipant> PArticipant);

	UFUNCTION(BlueprintCallable, Category = "Turn")
	void NextTurn();

	int32 GetCurrentIndex() const { return CurrentIndex; }
	int32 GetNumParticipants() const { return Participants.Num(); }

	UPROPERTY(BlueprintAssignable, Category = "Turn")
	FOnTurnEvent OnTurnStarted;

	UPROPERTY(BlueprintAssignable, Category = "Turn")
	FOnTurnEvent OnTurnEnded;

private:
	UPROPERTY()
	TArray<TScriptInterface<ITurnParticipant>> Participants;

	int32 CurrentIndex = INDEX_NONE;

	void EndCurrentTurn();
};
