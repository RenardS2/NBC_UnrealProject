#include "HumanoidController.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputMappingContext.h"
#include "InputAction.h"
#include "UObject/ConstructorHelpers.h"

AHumaniodController::AHumaniodController()
{
	static ConstructorHelpers::FObjectFinder<UInputMappingContext> _IMC(TEXT("/Game/Input/Humanoid_Character/IMC_Humanoid.IMC_Humanoid"));
	static ConstructorHelpers::FObjectFinder<UInputAction> _MOVE(TEXT("/Game/Input/Humanoid_Character/IA_Humanoid_Move.IA_Humanoid_Move"));
	static ConstructorHelpers::FObjectFinder<UInputAction> _LOOK(TEXT("/Game/Input/Humanoid_Character/IA_Humanoid_View.IA_Humanoid_View"));

	HumanoidPawn = nullptr;
	IMC = _IMC.Object;
	Move = _MOVE.Object;
	Look = _LOOK.Object;
}

void AHumaniodController::BeginPlay()
{
	Super::BeginPlay();
	if (ULocalPlayer* LocalPlayer = GetLocalPlayer())
	{
		if (UEnhancedInputLocalPlayerSubsystem* SubSystem =
			LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
		{
			if (nullptr != IMC)
			{
				SubSystem->AddMappingContext(IMC, 0);
			}
		}
	}
}