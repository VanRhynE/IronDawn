#include "IronDawnPlayerController.h"
#include "Character/RobotCharacter.h"
#include "GameFramework/SpringArmComponent.h"

AIronDawnPlayerController::AIronDawnPlayerController()
{
	bShowMouseCursor = true;
	PrimaryActorTick.bCanEverTick = true;
}

void AIronDawnPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	InputComponent->BindAction("ZoomIn", IE_Pressed, this, &AIronDawnPlayerController::OnZoomIn);
	InputComponent->BindAction("ZoomOut", IE_Pressed, this, &AIronDawnPlayerController::OnZoomOut);
}

void AIronDawnPlayerController::PlayerTick(float DeltaTime)
{
	Super::PlayerTick(DeltaTime);

	if (ARobotCharacter* Robot = GetPawn<ARobotCharacter>())
	{
		if (USpringArmComponent* Arm = Robot->GetCameraArm())
		{
			// Snap to default if close enough
			if (FMath::Abs(TargetArmLength - DefaultZoom) < ZoomSnapThreshold)
			{
				TargetArmLength = DefaultZoom;
			}

			// Smooth interpolation toward target
			Arm->TargetArmLength = FMath::FInterpTo(
				Arm->TargetArmLength,
				TargetArmLength,
				DeltaTime,
				ZoomInterpSpeed
			);
		}
	}
}

void AIronDawnPlayerController::OnZoomIn()
{
	TargetArmLength = FMath::Clamp(TargetArmLength - ZoomStep, MinZoom, MaxZoom);
}

void AIronDawnPlayerController::OnZoomOut()
{
	TargetArmLength = FMath::Clamp(TargetArmLength + ZoomStep, MinZoom, MaxZoom);
}