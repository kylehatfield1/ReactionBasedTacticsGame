// Copyright Epic Games, Inc. All Rights Reserved.

#include "ReactionBasedTacticsPlayerController.h"
#include "GameFramework/Pawn.h"
#include "AIController.h"
#include "Blueprint/AIBlueprintHelperLibrary.h"
#include "NiagaraSystem.h"
#include "NiagaraFunctionLibrary.h"
#include "ReactionBasedTacticsCharacter.h"
#include "Engine/World.h"
#include "EnhancedInputComponent.h"
#include "InputActionValue.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "Navigation/PathFollowingComponent.h"
#include "NavigationSystem.h"
#include "NavigationPath.h"
#include "Managers/TurnManager.h"
#include "GameStates/RBTGameState.h"
#include "ReactionBasedTacticsGameMode.h"


AReactionBasedTacticsPlayerController::AReactionBasedTacticsPlayerController()
{	
	PrimaryActorTick.bCanEverTick = true;
	
	bIsTouch = false;
	bMoveToMouseCursor = false;

	// configure the 
	bShowMouseCursor = true;
	DefaultMouseCursor = EMouseCursor::Default;
	CachedDestination = FVector::ZeroVector;
	FollowTime = 0.f;
}

void AReactionBasedTacticsPlayerController::BeginPlay()
{
	// Call the base class  
	Super::BeginPlay();

	if (IsLocalController())
	{
		if (ARBTGameState* GS = GetWorld()->GetGameState<ARBTGameState>())
		{
			GS->OnTurnParticipantChanged.AddDynamic(this, &AReactionBasedTacticsPlayerController::OnTurnParticipantChanged);
		
			OnTurnParticipantChanged(GS->CurrentTurnParticipant);
		}
	}
}

void AReactionBasedTacticsPlayerController::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);


}

bool AReactionBasedTacticsPlayerController::Server_SetMoveDestination_Validate(const FVector& Dest)
{
	return true;
}

void AReactionBasedTacticsPlayerController::OnTurnParticipantChanged(AActor* NewParticipant)
{
	APawn* MyPawn = GetPawn();
	bIsMyTurn = (MyPawn && MyPawn == NewParticipant);
}



void AReactionBasedTacticsPlayerController::SetupInputComponent()
{
	// set up gameplay key bindings
	Super::SetupInputComponent();

	// Add Input Mapping Context
	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
	{
		Subsystem->AddMappingContext(DefaultMappingContext, 0);
	}

	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent))
	{
		// Setup mouse input events
		EnhancedInputComponent->BindAction(SetDestinationClickAction, ETriggerEvent::Started, this, &AReactionBasedTacticsPlayerController::OnInputStarted);
		EnhancedInputComponent->BindAction(SetDestinationClickAction, ETriggerEvent::Triggered, this, &AReactionBasedTacticsPlayerController::OnSetDestinationTriggered);
		EnhancedInputComponent->BindAction(SetDestinationClickAction, ETriggerEvent::Completed, this, &AReactionBasedTacticsPlayerController::OnSetDestinationReleased);
		EnhancedInputComponent->BindAction(SetDestinationClickAction, ETriggerEvent::Canceled, this, &AReactionBasedTacticsPlayerController::OnSetDestinationReleased);
		EnhancedInputComponent->BindAction(EndTurnAction, ETriggerEvent::Triggered, this, &AReactionBasedTacticsPlayerController::OnEndTurnPressed);

		// Setup touch input events
		//EnhancedInputComponent->BindAction(SetDestinationTouchAction, ETriggerEvent::Started, this, &AReactionBasedTacticsPlayerController::OnInputStarted);
		//EnhancedInputComponent->BindAction(SetDestinationTouchAction, ETriggerEvent::Triggered, this, &AReactionBasedTacticsPlayerController::OnTouchTriggered);
		//EnhancedInputComponent->BindAction(SetDestinationTouchAction, ETriggerEvent::Completed, this, &AReactionBasedTacticsPlayerController::OnTouchReleased);
		//EnhancedInputComponent->BindAction(SetDestinationTouchAction, ETriggerEvent::Canceled, this, &AReactionBasedTacticsPlayerController::OnTouchReleased);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("'%s' Failed to find an Enhanced Input Component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
	}
}

void AReactionBasedTacticsPlayerController::OnInputStarted()
{
	if (!bAwaitingMoveComplete)
	{
		StopMovement();
	}
}

void AReactionBasedTacticsPlayerController::OnSetDestinationTriggered()
{
	if (!bAwaitingMoveComplete)
	{
		// We flag that the input is being pressed
		FollowTime += GetWorld()->GetDeltaSeconds();
	}
}

void AReactionBasedTacticsPlayerController::OnSetDestinationReleased()
{
	UE_LOG(LogTemp, Warning, TEXT("Client: OnSetDestinationReleased"));

	if (!bIsMyTurn || bAwaitingMoveComplete)
	{
		return;
	}

	UE_LOG(LogTemp, Warning, TEXT("Client: Passed bAwaitingMoveComplete check"));
	// Raycast under cursor
	FHitResult Hit;
	bool bHit = GetHitResultUnderCursor(ECC_Visibility, false, Hit);
	if (!bHit) return;

	Server_SetMoveDestination(Hit.Location);
}

void AReactionBasedTacticsPlayerController::OnEndTurnPressed(const FInputActionValue& Value)
{
	UE_LOG(LogTemp, Warning, TEXT("End Turn Pressed."))
	if (bIsMyTurn && !bAwaitingMoveComplete)
	{
		Server_EndTurn();
	}
}

void AReactionBasedTacticsPlayerController::Server_EndTurn_Implementation()
{
	UE_LOG(LogTemp, Warning, TEXT("Server_EndTurn_Implementation"))
	if (AReactionBasedTacticsGameMode* GM = GetWorld()->GetAuthGameMode<AReactionBasedTacticsGameMode>())
	{
		if (UTurnManager* TM = GM->GetTurnManager())
		{
			UObject* CurrentObj = TM->GetCurrentParticipantObject();

			if (APawn* MyPawn = GetPawn())
			{
				if (CurrentObj && CurrentObj != MyPawn)
				{
					return;
				}
				else
				{	
					UE_LOG(LogTemp, Warning, TEXT("TM->NextTurn()"))
					TM->NextTurn();
				}
			}
		}
	}
}

void AReactionBasedTacticsPlayerController::Server_SetMoveDestination_Implementation(const FVector& Destination)
{
	UE_LOG(LogTemp, Warning, TEXT("Server: Server_SetMoveDestination_Implementation"));
	// Build NavPath and measure length
	APawn* MyPawn = GetPawn();

	UNavigationSystemV1* NavSys = FNavigationSystem::GetCurrent<UNavigationSystemV1>(GetWorld());
	if (!NavSys)
	{
		UE_LOG(LogTemp, Warning, TEXT("Invlaid NavSys"));

	}
	UNavigationPath* NavPath = UNavigationSystemV1::FindPathToLocationSynchronously(
		GetWorld(), MyPawn->GetActorLocation(), Destination);
	if (!NavPath || NavPath->PathPoints.Num() < 2)
	{
		if (!NavPath) {
			UE_LOG(LogTemp, Warning, TEXT("Invlaid NavPath"));
		}
		UE_LOG(LogTemp, Warning, TEXT("Less than 2 nav points or invlaid NavPath"));
		return;
	}
	float TotalPathLen = 0.f;
	for (int32 i = 1; i < NavPath->PathPoints.Num(); ++i)
	{
		TotalPathLen += FVector::Dist(NavPath->PathPoints[i - 1], NavPath->PathPoints[i]);
	}

	// Clamp by remaining movement
	FVector FinalDestination = Destination;
	float UsedPathLen = TotalPathLen;
	if (ITurnParticipant* TP = Cast<ITurnParticipant>(MyPawn))
	{
		float Remaining = TP->GetRemainingMovementPoints();
		if (TotalPathLen > Remaining)
		{
			float Accumulated = 0.f;
			for (int32 i = 1; i < NavPath->PathPoints.Num(); ++i)
			{
				const FVector& Prev = NavPath->PathPoints[i - 1];
				const FVector& Curr = NavPath->PathPoints[i];
				float SegmentLen = FVector::Dist(Prev, Curr);

				if (Accumulated + SegmentLen >= Remaining)
				{
					float Ratio = (Remaining - Accumulated) / SegmentLen;
					FinalDestination = FMath::Lerp(Prev, Curr, Ratio);
					UsedPathLen = Remaining;
					break;
				}

				Accumulated += SegmentLen;
			}
		}
		TP->ModifyMovementPoints(-UsedPathLen);
	}

	UE_LOG(LogTemp, Warning,
		TEXT("Server: Moving pawn %s to %s"),
		*MyPawn->GetName(),
		*FinalDestination.ToString()
	);
	// We move there and spawn some particles
	CachedDestination = FinalDestination;
	bAwaitingMoveComplete = true;
	UAIBlueprintHelperLibrary::SimpleMoveToLocation(this, CachedDestination);
	UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, FXCursor, CachedDestination, FRotator::ZeroRotator, FVector(1.f, 1.f, 1.f), true, true, ENCPoolMethod::None, true);

	if (UPathFollowingComponent* PFC = FindComponentByClass<UPathFollowingComponent>())
	{
		PFC->OnRequestFinished.RemoveAll(this);
		PFC->OnRequestFinished.AddUObject(this, &ThisClass::HandleMoveFinished);
	}
}

void AReactionBasedTacticsPlayerController::HandleMoveFinished(FAIRequestID RequestID, const FPathFollowingResult& Result)
{
	bAwaitingMoveComplete = false;

	UE_LOG(LogTemp, Warning, TEXT("Move finished with result code: %s"), *UEnum::GetValueAsString(Result.Code));
}

bool AReactionBasedTacticsPlayerController::Server_EndTurn_Validate()
{
	return true;
}

// Triggered every frame when the input is held down
void AReactionBasedTacticsPlayerController::OnTouchTriggered()
{
	//bIsTouch = true;
	//OnSetDestinationTriggered();
}

void AReactionBasedTacticsPlayerController::OnTouchReleased()
{
	//bIsTouch = false;
	//OnSetDestinationReleased();
}
