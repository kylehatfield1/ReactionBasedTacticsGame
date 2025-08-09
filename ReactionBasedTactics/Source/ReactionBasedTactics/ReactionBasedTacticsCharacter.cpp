// Copyright Epic Games, Inc. All Rights Reserved.

#include "ReactionBasedTacticsCharacter.h"
#include "UObject/ConstructorHelpers.h"
#include "Camera/CameraComponent.h"
#include "Components/DecalComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/SpringArmComponent.h"
#include "Materials/Material.h"
#include "Engine/World.h"
#include "ReactionBasedTacticsGameMode.h"

AReactionBasedTacticsCharacter::AReactionBasedTacticsCharacter()
{
	// Set size for player capsule
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);

	// Don't rotate character to camera direction
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// Configure character movement
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.f, 540.f, 0.f);
	GetCharacterMovement()->bConstrainToPlane = true;
	GetCharacterMovement()->bSnapToPlaneAtStart = true;

	// Create the camera boom component
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));

	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->SetUsingAbsoluteRotation(true);
	CameraBoom->TargetArmLength = 800.f;
	CameraBoom->SetRelativeRotation(FRotator(-60.f, 0.f, 0.f));
	CameraBoom->bDoCollisionTest = false;

	// Create the camera component
	TopDownCameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("TopDownCamera"));

	TopDownCameraComponent->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	TopDownCameraComponent->bUsePawnControlRotation = false;

	// Activate ticking in order to update the cursor every frame.
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;
}

void AReactionBasedTacticsCharacter::BeginPlay()
{
	Super::BeginPlay();

	// stub
}

void AReactionBasedTacticsCharacter::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);

}

void AReactionBasedTacticsCharacter::BeginTurn()
{
	// Reset your movement budget
	RemainingMovementPoints = MaxMovementPoints;
	// TODO: notify UI / play a ‘your turn begins’ effect
}

void AReactionBasedTacticsCharacter::EndTurn()
{
	// Cleanup any turn-specific state
	RemainingMovementPoints = 0.f;
	// TODO: notify UI / play a ‘turn over’ effect
}

void AReactionBasedTacticsCharacter::ModifyMovementPoints(float Delta)
{
	RemainingMovementPoints = FMath::Clamp(RemainingMovementPoints + Delta, 0.f, MaxMovementPoints);
	UE_LOG(LogTemp, Warning, TEXT("Remaining Movement Points: %f"), RemainingMovementPoints)
}

void AReactionBasedTacticsCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	if (HasAuthority() && GetClass()->ImplementsInterface(UTurnParticipant::StaticClass()))
	{
		RegisterSelfWithTurnManager();
	}
}

void AReactionBasedTacticsCharacter::UnPossessed()
{
	if (HasAuthority() && GetClass()->ImplementsInterface(UTurnParticipant::StaticClass()))
	{
		UnregisterSelfWithTurnManager();
	}
	Super::UnPossessed();
}

void AReactionBasedTacticsCharacter::RegisterSelfWithTurnManager()
{
	if (AReactionBasedTacticsGameMode* GM = GetWorld()->GetAuthGameMode<AReactionBasedTacticsGameMode>())
	{
		if (UTurnManager* TM = GM->GetTurnManager())
		{
			TScriptInterface<ITurnParticipant> ParticipantRef;
			ParticipantRef.SetObject(this);
			ParticipantRef.SetInterface(Cast<ITurnParticipant>(this));
			TM->AddParticipant(ParticipantRef);

			if (TM->GetCurrentIndex() == INDEX_NONE && TM->GetNumParticipants() > 0)
			{
				TM->NextTurn();
			}
		}
	}
}

void AReactionBasedTacticsCharacter::UnregisterSelfWithTurnManager()
{
	if (AReactionBasedTacticsGameMode* GM = GetWorld()->GetAuthGameMode<AReactionBasedTacticsGameMode>())
	{
		if (UTurnManager* TM = GM->GetTurnManager())
		{
			TScriptInterface<ITurnParticipant> ParticipantRef;
			ParticipantRef.SetObject(this);
			ParticipantRef.SetInterface(Cast<ITurnParticipant>(this));
			TM->RemoveParticipant(ParticipantRef);
		}
	}
}