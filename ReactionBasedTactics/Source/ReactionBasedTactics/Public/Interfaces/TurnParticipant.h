// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "TurnParticipant.generated.h"


UINTERFACE(BlueprintType)
class UTurnParticipant : public UInterface
{
	GENERATED_BODY()
};


class REACTIONBASEDTACTICS_API ITurnParticipant
{
	GENERATED_BODY()

public:
	virtual void BeginTurn() = 0;

	virtual void EndTurn() = 0;

	virtual float GetMaxMovementPoints() const = 0;

	virtual float GetRemainingMovementPoints() const = 0;

	virtual void ModifyMovementPoints(float Delta) = 0;
};
