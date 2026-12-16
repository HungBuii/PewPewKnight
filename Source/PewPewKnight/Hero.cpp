// Fill out your copyright notice in the Description page of Project Settings.


#include "Hero.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "HeroPlayerController.h"

AHero::AHero()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AHero::BeginPlay()
{
	Super::BeginPlay();

	AHeroPlayerController* GunSurvivorPlayerController = Cast<AHeroPlayerController>(Controller);
	if (GunSurvivorPlayerController)
	{
		UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>
			(GunSurvivorPlayerController->GetLocalPlayer());

		if (Subsystem)
		{
			Subsystem->AddMappingContext(InputMappingContext, 0);
		}
	}
}

void AHero::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AHero::Move);
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Completed, this, &AHero::MoveCompleted);
	}
}

void AHero::Move(const FInputActionValue& Value)
{
	FVector2D MoveActionValue = Value.Get<FVector2D>();
	GEngine->AddOnScreenDebugMessage(1, 10.f, FColor::White, MoveActionValue.ToString());
	CurrentMoveValue = MoveActionValue;

	if (abs(MoveActionValue.Y) > 0)
	{
		FVector CurrentLocation = GetActorLocation();

		FVector DistanceToMove = GetActorUpVector() * Speed * MoveActionValue.Y * GetWorld()->GetDeltaSeconds();
		FVector NewLocation = CurrentLocation + DistanceToMove;
		SetActorLocation(NewLocation);
	}

	if (abs(MoveActionValue.X) > 0)
	{
		UpdateDirection(MoveActionValue.X);

		FVector CurrentLocation = GetActorLocation();

		FVector DistanceToMove = GetActorForwardVector() * Speed * GetWorld()->GetDeltaSeconds();
		FVector NewLocation = CurrentLocation + DistanceToMove;
		SetActorLocation(NewLocation);
	}
}

void AHero::MoveCompleted()
{
	CurrentMoveValue = FVector2D::ZeroVector;
}

void AHero::UpdateDirection(float MoveDirection)
{
	AHeroPlayerController* GunSurvivorPlayerController = Cast<AHeroPlayerController>(Controller);
	FRotator CurrentRotation = GunSurvivorPlayerController->GetControlRotation();
	
	if (MoveDirection > 0.f)
	{
		if (CurrentRotation.Yaw != 0.f)
		{
			GunSurvivorPlayerController->SetControlRotation(FRotator(CurrentRotation.Pitch, 0.f, CurrentRotation.Roll));
		}
	}
	
	if (MoveDirection < 0.f)
	{
		if (CurrentRotation.Yaw != 180.f)
		{
			GunSurvivorPlayerController->SetControlRotation(FRotator(CurrentRotation.Pitch, 180.f, CurrentRotation.Roll));
		}
	}
}

void AHero::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

FVector2D AHero::GetCurrentMoveValue() const
{
	return CurrentMoveValue;
}
