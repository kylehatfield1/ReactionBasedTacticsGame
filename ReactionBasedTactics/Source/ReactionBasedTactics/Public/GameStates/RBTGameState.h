// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "RBTGameState.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTurnParticipantChanged, AActor*, NewParticipant);

/**
 * Holds current turn participant and replicates it to clients.
 */
UCLASS()
class REACTIONBASEDTACTICS_API ARBTGameState : public AGameStateBase
{
	GENERATED_BODY()
public:
	UPROPERTY(ReplicatedUsing = OnRep_CurrentTurnParticicpant)
	AActor* CurrentTurnParticipant = nullptr;

	UPROPERTY(BlueprintAssignable)
	FOnTurnParticipantChanged OnTurnParticipantChanged;

	UFUNCTION()
	void OnRep_CurrentTurnParticicpant();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
/*
*/
};
