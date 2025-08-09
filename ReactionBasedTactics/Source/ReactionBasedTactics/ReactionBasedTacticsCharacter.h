// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Interfaces/TurnParticipant.h"
#include "ReactionBasedTacticsCharacter.generated.h"

/**
 *  A controllable top-down perspective character
 */


UCLASS(abstract)
class AReactionBasedTacticsCharacter : public ACharacter, public ITurnParticipant
{
	GENERATED_BODY()

protected:
	/** How many units this character can move each turn */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Turn")
	float MaxMovementPoints = 6000.f;

	virtual void PossessedBy(AController* NewController) override;

	virtual void UnPossessed() override;


private:

	/** Top down camera */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	class UCameraComponent* TopDownCameraComponent;

	/** Camera boom positioning the camera above the character */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	class USpringArmComponent* CameraBoom;

	/** Tracks how many points remain during this turn */
	float RemainingMovementPoints = 0.f;

	void RegisterSelfWithTurnManager();
	void UnregisterSelfWithTurnManager();

public:
	/** Constructor */
	AReactionBasedTacticsCharacter();

	/** Initialization */
	virtual void BeginPlay() override;

	/** Update */
	virtual void Tick(float DeltaSeconds) override;

	/** Returns the camera component **/
	FORCEINLINE class UCameraComponent* GetTopDownCameraComponent() const { return TopDownCameraComponent; }

	/** Returns the Camera Boom component **/
	FORCEINLINE class USpringArmComponent* GetCameraBoom() const { return CameraBoom; }

	virtual void BeginTurn() override;

	virtual void EndTurn() override;

	virtual float GetMaxMovementPoints() const override { return MaxMovementPoints; }

	virtual float GetRemainingMovementPoints() const override { return RemainingMovementPoints; }

	virtual void ModifyMovementPoints(float Delta) override;

};

