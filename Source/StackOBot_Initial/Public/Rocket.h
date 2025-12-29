
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Rocket.generated.h"

UCLASS()
class STACKOBOT_INITIAL_API ARocket : public AActor
{
	GENERATED_BODY()

public:
	ARocket();
	virtual void Tick(float DeltaTime) override;

protected:
	virtual void BeginPlay() override;

public:
};
