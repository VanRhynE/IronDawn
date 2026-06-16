#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "IronDawnPlayerController.generated.h"

UCLASS()
class IRONDAWN_API AIronDawnPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	AIronDawnPlayerController();

protected:
	virtual void PlayerTick(float DeltaTime) override;
	virtual void SetupInputComponent() override;

private:
	void OnZoomIn();
	void OnZoomOut();

	// Target we interpolate toward
	float TargetArmLength = 1000.f;

	UPROPERTY(EditDefaultsOnly, Category = "Camera")
	float ZoomStep = 150.f;

	UPROPERTY(EditDefaultsOnly, Category = "Camera")
	float MinZoom = 300.f;

	UPROPERTY(EditDefaultsOnly, Category = "Camera")
	float MaxZoom = 1200.f;

	UPROPERTY(EditDefaultsOnly, Category = "Camera")
	float DefaultZoom = 1000.f;

	UPROPERTY(EditDefaultsOnly, Category = "Camera")
	float ZoomSnapThreshold = 130.f;

	UPROPERTY(EditDefaultsOnly, Category = "Camera")
	float ZoomInterpSpeed = 8.f;
};