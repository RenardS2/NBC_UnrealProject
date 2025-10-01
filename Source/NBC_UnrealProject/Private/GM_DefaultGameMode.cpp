#include "GM_DefaultGameMode.h"
#include "GameFramework/GameModeBase.h"
#include "C_CPP_PMCOperator1.h"
#include "HumanoidController.h"


AGM_DefaultGameMode::AGM_DefaultGameMode()
{
	DefaultPawnClass = AC_CPP_PMCOperator1::StaticClass();
	PlayerControllerClass = AHumaniodController::StaticClass();
}