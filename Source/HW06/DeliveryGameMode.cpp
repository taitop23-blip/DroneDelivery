#include "DeliveryGameMode.h"
#include "DeliveryPlayerState.h"
#include "DronePawn.h" 

ADeliveryGameMode::ADeliveryGameMode()
{
    PlayerStateClass = ADeliveryPlayerState::StaticClass();

    DefaultPawnClass = ADronePawn::StaticClass();
}