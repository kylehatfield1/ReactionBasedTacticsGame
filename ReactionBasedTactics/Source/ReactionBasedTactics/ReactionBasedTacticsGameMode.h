// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "ReactionBasedTacticsGameMode.generated.h"

/**
 *  Simple Game Mode for a top-down perspective game
 *  Sets the default gameplay framework classes
 *  Check the Blueprint derived class for the set values
 */
UCLASS(abstract)
class AReactionBasedTacticsGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:

	/** Constructor */
	AReactionBasedTacticsGameMode();

	virtual void PostLogin(APlayerController* NewPlayer) override;
	virtual void Logout(AController* Exiting) override;

	FORCEINLINE class UTurnManager* GetTurnManager() const { return TurnManager; }

protected:
	virtual void BeginPlay() override;

private:
	UPROPERTY()
	class UTurnManager* TurnManager;

	UFUNCTION()
	void HandleTurnStarted(UObject* ParticipantObject);

	void HandlePlayerPawnChanged(APawn* NewPawn);

	void EnsureTurnManager();
};



