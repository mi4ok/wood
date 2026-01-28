#include "LumberjackGameMode.h"
#include "LumberjackCharacter.h"
#include "UObject/ConstructorHelpers.h"

ALumberjackGameMode::ALumberjackGameMode() {
    DefaultPawnClass = ALumberjackCharacter::StaticClass();
}
