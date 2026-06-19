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

	// Discrete zoom levels — index into this array
	UPROPERTY(EditDefaultsOnly, Category = "Camera")
	TArray<float> ZoomLevels = { 700.f, 1000.f, 1400.f };

	UPROPERTY(EditDefaultsOnly, Category = "Camera")
	int32 DefaultZoomIndex = 1;

	UPROPERTY(EditDefaultsOnly, Category = "Camera")
	float ZoomInterpSpeed = 10.f;

	int32 CurrentZoomIndex = 1;
};