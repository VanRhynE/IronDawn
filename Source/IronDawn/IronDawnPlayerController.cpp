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

	CurrentZoomIndex = DefaultZoomIndex;
}

void AIronDawnPlayerController::PlayerTick(float DeltaTime)
{
	Super::PlayerTick(DeltaTime);

	if (ZoomLevels.Num() == 0) return;

	if (ARobotCharacter* Robot = GetPawn<ARobotCharacter>())
	{
		if (USpringArmComponent* Arm = Robot->GetCameraArm())
		{
			const float TargetLength = ZoomLevels[CurrentZoomIndex];

			Arm->TargetArmLength = FMath::FInterpTo(
				Arm->TargetArmLength,
				TargetLength,
				DeltaTime,
				ZoomInterpSpeed
			);
		}
	}
}

void AIronDawnPlayerController::OnZoomIn()
{
	if (ZoomLevels.Num() == 0) return;
	CurrentZoomIndex = FMath::Clamp(CurrentZoomIndex - 1, 0, ZoomLevels.Num() - 1);
}

void AIronDawnPlayerController::OnZoomOut()
{
	if (ZoomLevels.Num() == 0) return;
	CurrentZoomIndex = FMath::Clamp(CurrentZoomIndex + 1, 0, ZoomLevels.Num() - 1);
}