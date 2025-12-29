#include "RocketLauncher.h"
#include "Rocket.h"
#include "RocketTarget.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/KismetSystemLibrary.h"

ARocketLauncher::ARocketLauncher()
{
	PrimaryActorTick.bCanEverTick = true;

	LauncherHandle = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("LauncherHandle"));
	LauncherHandle->SetupAttachment(RootComponent);

	LauncherHead = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("LauncherHead"));
	LauncherHead->SetupAttachment(LauncherHandle);
}

void ARocketLauncher::BeginPlay()
{
	Super::BeginPlay();
	ReloadRockets();

	InitializeRocketLaunchTimeline();
}

void ARocketLauncher::InitializeRocketLaunchTimeline()
{
	if (LaunchProgressCurve == nullptr || RocketLaunchDuration < 0.001f)
	{
		UKismetSystemLibrary::PrintString(this,
		                                  TEXT("Alpha Curve is nullptr OR Duration is less than threshold"));
		return;
	}

	TimelineUpdateDelegate.BindUFunction(this, GET_FUNCTION_NAME_CHECKED(ARocketLauncher, OnTimelineUpdate));
	RocketLaunchTimeline.AddInterpFloat(LaunchProgressCurve, TimelineUpdateDelegate);

	TimelineFinishedDelegate.BindUFunction(this, GET_FUNCTION_NAME_CHECKED(ARocketLauncher, OnTimelineFinished));
	RocketLaunchTimeline.SetTimelineFinishedFunc(TimelineFinishedDelegate);

	RocketLaunchTimeline.SetPlayRate(1.0f / RocketLaunchDuration);
}

void ARocketLauncher::OnRocketLaunchUpdate(float Ratio)
{
}

void ARocketLauncher::OnRocketLaunchedFinished()
{
}

void ARocketLauncher::OnTimelineUpdate(float Ratio)
{
	if (ActiveRocket == nullptr)
		return;

	auto TargetLocation = ActiveRocket->GetActorLocation() + 
		ActiveRocket->GetActorForwardVector().GetSafeNormal() * 25.0f;
	if (Ratio < 0.1f)
	{
		ActiveRocket->SetActorLocation(FMath::Lerp(
			ActiveRocket->GetActorLocation(), TargetLocation, Ratio * 10.0f));
	}
	else
	{
		TargetLocation = RocketTargetActor == nullptr
			                 ? ActiveRocket->GetActorLocation() + ActiveRocket->GetActorForwardVector() * 1000.0f
			                 : RocketTargetActor->GetActorLocation();

		FRotator LookAtRot = UKismetMathLibrary::FindLookAtRotation(ActiveRocket->GetActorLocation(), TargetLocation);
		FRotator NewRotation = FMath::RInterpTo(
			ActiveRocket->GetActorRotation(), LookAtRot, GetWorld()->GetDeltaSeconds(), 5.0f);
		ActiveRocket->SetActorRotation(NewRotation);

		ActiveRocket->SetActorLocation(FMath::Lerp(
			ActiveRocket->GetActorLocation(),
			TargetLocation,
			(Ratio - 0.1f) / 0.9f));
	}
}

void ARocketLauncher::OnTimelineFinished()
{
	bIsLaunchingRocket = false;
	ActiveRocket = nullptr;
}

void ARocketLauncher::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	RocketLaunchTimeline.TickTimeline(DeltaTime);
}

void ARocketLauncher::TraceForRocketTarget()
{
	auto PC = GetWorld()->GetFirstPlayerController();
	if (PC == nullptr)
		return;

	auto CameraManager = PC->PlayerCameraManager;

	FHitResult HitResult;
	FVector Start = CameraManager->GetCameraLocation();
	FVector End = Start + CameraManager->GetCameraRotation().Vector() * 10000.0f;

	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);

	GetWorld()->LineTraceSingleByChannel(HitResult, Start, End, ECC_Visibility, Params);

	if (auto HitRocketTarget = Cast<ARocketTarget>(HitResult.GetActor()))
		RocketTargetActor = HitRocketTarget;
	else
		RocketTargetActor = nullptr;

	auto TargetName = RocketTargetActor == nullptr ? FName("No Target Found") : *RocketTargetActor->GetName();
	UKismetSystemLibrary::PrintString(this,
	                                  FString::Printf(TEXT("Rocket Target: %s"), *TargetName.ToString()));
}

void ARocketLauncher::LaunchRocket()
{
	if (!bIsInAimingMode || bIsLaunchingRocket || Rockets.Num() == 0)
		return;

	TraceForRocketTarget();

	bIsLaunchingRocket = true;
	ActiveRocket = Rockets.Pop();
	ActiveRocket->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);

	RocketLaunchTimeline.PlayFromStart();
	if (!TimelineHasInitialized)
	{
		bIsLaunchingRocket = false;
		UKismetSystemLibrary::PrintString(this, TEXT("Timeline has not been initialized"),
		                                  true, true, FLinearColor::Red);
		return;
	}

	OnRocketLaunched();
}

void ARocketLauncher::ReloadRockets()
{
	if (!(GetWorld() && RocketClass))
		return;

	int AvailableRockets = GetAvailableRockets();
	for (int i = AvailableRockets; i < RocketPlaceHolders.Num(); i++)
	{
		if (ARocket* NewRocket = GetWorld()->SpawnActor<ARocket>(RocketClass,
		                                                         RocketPlaceHolders[i]->GetComponentTransform()))
		{
			NewRocket->SetOwner(this);
			NewRocket->AttachToComponent(LauncherHead, FAttachmentTransformRules::KeepWorldTransform);
			Rockets.Add(NewRocket);
		}
	}
}
