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
}

void AIronDawnPlayerController::OnZoomIn()
{
	if (ARobotCharacter* Robot = GetPawn<ARobotCharacter>())
	{
		if (USpringArmComponent* Arm = Robot->GetCameraArm())
		{
			Arm->TargetArmLength = FMath::Clamp(
				Arm->TargetArmLength - ZoomStep, MinZoom, MaxZoom);
		}
	}
}

void AIronDawnPlayerController::OnZoomOut()
{
	if (ARobotCharacter* Robot = GetPawn<ARobotCharacter>())
	{
		if (USpringArmComponent* Arm = Robot->GetCameraArm())
		{
			Arm->TargetArmLength = FMath::Clamp(
				Arm->TargetArmLength + ZoomStep, MinZoom, MaxZoom);
		}
	}
}