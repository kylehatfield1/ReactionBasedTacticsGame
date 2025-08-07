// Fill out your copyright notice in the Description page of Project Settings.


#include "GameStates/RBTGameState.h"
#include "Net/UnrealNetwork.h"

void ARBTGameState::OnRep_CurrentTurnParticicpant()
{
	//OnTurnParticipantChanged.Broadcast(CurrentTurnParticipant);
}

void ARBTGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ARBTGameState, CurrentTurnParticipant);
}
