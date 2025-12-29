#include "Rocket.h"


ARocket::ARocket()
{
	PrimaryActorTick.bCanEverTick = true;
}

void ARocket::BeginPlay()
{
	Super::BeginPlay();
	
}

void ARocket::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

