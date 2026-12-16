// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy.h"

#include "DrawDebugHelpers.h"
#include "Hero.h"
#include "Components/CapsuleComponent.h"
#include "Kismet/GameplayStatics.h"

void AEnemy::BeginPlay()
{
	Super::BeginPlay();

	if (Hero == nullptr)
	{
		Hero = Cast<AHero>(UGameplayStatics::GetActorOfClass(this, HeroClass));
	}

	GetCapsuleComponent()->OnComponentBeginOverlap.AddDynamic(this, &AEnemy::OverlapBegin);
}

void AEnemy::FollowTarget()
{
	FVector HeroLocation = Hero->GetActorLocation();
	FVector CurrentLocation = GetActorLocation();
	
	DrawDebugLine(
		GetWorld(), // World object
		CurrentLocation + FVector(0.f, 10.f, 0.f), // Start of the line
		HeroLocation + FVector(0.f, 10.f, 0.f), // End of the line
		FColor::Red, // Line color
		false, // Persistent?
		0.1f, // Duration
		0, // Depth priority
		1.0f // Line thickness
	);
	
	FVector DistanceToMove = HeroLocation - CurrentLocation;
	float DistanceToMoveLength = DistanceToMove.Size();
	if (DistanceToMoveLength >= StopDistance)
	{
		DistanceToMove.Normalize();
		UpdateDirection(DistanceToMove.X);
		FVector NewLocation = CurrentLocation + (DistanceToMove * Speed * GetWorld()->GetDeltaSeconds());
		SetActorLocation(NewLocation);
	}

	
}

void AEnemy::UpdateDirection(float MoveDirection)
{
	FRotator CurrentRotation = GetActorRotation();

	if (MoveDirection >= 0.f)
	{
		if (CurrentRotation.Yaw != 0.f)
		{
			SetActorRotation(FRotator(CurrentRotation.Pitch, 0.f, CurrentRotation.Roll));
		}
	}
	else
	{
		if (CurrentRotation.Yaw != 180.f)
		{
			SetActorRotation(FRotator(CurrentRotation.Pitch, 180.f, CurrentRotation.Roll));
		}
	}
}

void AEnemy::OverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp,
                          int OtherBodyIndex, bool FromSweep, const FHitResult& SweepResult)
{
	if (OtherActor == Hero)
	{
		UE_LOG(LogTemp, Log, TEXT("OtherActor Hit: %s"), *OtherActor->GetName());
	}
}

void AEnemy::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (Hero != nullptr)
	{
		FollowTarget();
	}
}
