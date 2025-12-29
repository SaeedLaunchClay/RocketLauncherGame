#pragma once

#include "CoreMinimal.h"
#include "Components/TimelineComponent.h"
#include "GameFramework/Actor.h"
#include "RocketLauncher.generated.h"

class ARocketTarget;
class ARocket;

UCLASS()
class STACKOBOT_INITIAL_API ARocketLauncher : public AActor
{
	GENERATED_BODY()

// Methods
public:	
	ARocketLauncher();
	virtual void Tick(float DeltaTime) override;

	UFUNCTION(BlueprintCallable, Category = "RocketLauncher|Events")
	void LaunchRocket();
	
	UFUNCTION(BlueprintImplementableEvent, Category = "RocketLauncher|Events")
	void OnRocketLaunched();
	
	UFUNCTION(BlueprintCallable, Category = "RocketLauncher|Events")
	void ReloadRockets();
	
	UFUNCTION(BlueprintCallable, Category = "RocketLauncher|Info")
	int GetAvailableRockets() {return Rockets.Num();}
	

protected:
	virtual void BeginPlay() override;
	
	// An event that will be called over the duration of rocket launch 
	// to update the behavior of a rocket after launch and before collision
	UFUNCTION()
	void OnRocketLaunchUpdate(float Ratio);
	
	// An event that will be called after rocket launch finish and rocket reached the target
	UFUNCTION()
	void OnRocketLaunchedFinished();
	
	UFUNCTION()
	void OnTimelineUpdate(float Ratio);
	
	UFUNCTION()
	void OnTimelineFinished();
	
	void TraceForRocketTarget();
	
private:
	void InitializeRocketLaunchTimeline();

// Members
public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "RocketLauncher|Properties")
	TSubclassOf<ARocket> RocketClass;	
	
protected:
	/// General properties
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "RocketLauncher|Properties")
	TArray<USceneComponent*> RocketPlaceHolders;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "RocketLauncher|Properties")
	TArray<ARocket*> Rockets;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "RocketLauncher|Properties")
	AActor* ActiveRocket;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "RocketLauncher|Properties")
	ARocketTarget* RocketTargetActor;
	
	/// Components
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "RocketLauncher|Components")
	UStaticMeshComponent* LauncherHandle;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "RocketLauncher|Components")
	UStaticMeshComponent* LauncherHead;
	
	/// Timeline properties
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "RocketLauncher|Timeline")
	UCurveFloat* LaunchProgressCurve;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "RocketLauncher|Timeline")
	float RocketLaunchDuration = 3.0f;
	
	/// Conditions
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "RocketLauncher|Conditions")
	bool bIsInAimingMode = false;
	
private:
	FTimeline RocketLaunchTimeline;
	FOnTimelineFloat TimelineUpdateDelegate;
	FOnTimelineEvent TimelineFinishedDelegate;
	bool TimelineHasInitialized = false;
	
	bool bIsLaunchingRocket = false;
};
