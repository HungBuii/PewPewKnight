// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PaperZDCharacter.h"
#include "Hero.generated.h"

struct FInputActionValue;
class UInputAction;
/**
 * 
 */
UCLASS()
class PEWPEWKNIGHT_API AHero : public APaperZDCharacter
{
	GENERATED_BODY()
	
private:
	/** Input */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category= "Input", meta = (AllowPrivateAccess = "true"))
	class UInputMappingContext* InputMappingContext;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category= "Input", meta = (AllowPrivateAccess = "true"))
	UInputAction* MoveAction;
	
	/** Speed */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category= "Speed", meta = (AllowPrivateAccess = "true"))
	float Speed = 100.f;
	
	/** Store move value when press button */
	FVector2D CurrentMoveValue = FVector2D::ZeroVector;
	
public:
	AHero();
	
protected:
	virtual void BeginPlay() override;
	
	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	
	/** Move action */
	void Move(const FInputActionValue& Value);
	void MoveCompleted();
	
	/** Update direction hero */
	void UpdateDirection(float MoveDirection);
	
	virtual void Tick(float DeltaTime) override;
	
	/** Get move value when press button */
	UFUNCTION(BlueprintCallable, Category = "Input Value")
	FVector2D GetCurrentMoveValue() const;
};
