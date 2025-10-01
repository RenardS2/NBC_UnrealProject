#pragma once

#include "CoreMinimal.h"
#include "InputActionValue.h"
#include "GameFramework/PlayerController.h"
#include "HumanoidController.generated.h"

class UInputMappingContext;
class UInputAction;
class APawn;

UCLASS()
class NBC_UNREALPROJECT_API AHumaniodController : public APlayerController
{
    GENERATED_BODY()

public:
    AHumaniodController();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
    UInputMappingContext* IMC;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
    UInputAction* Move;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
    UInputAction* Look;

protected:
    virtual void BeginPlay() override;

private:
    UPROPERTY(EditAnywhere, Category = "Pawn")
    APawn* HumanoidPawn;
};
