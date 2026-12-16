// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PaperZDCharacter.h"
#include "Enemy.generated.h"

class AHero;
/**
 * 
 */
UCLASS()
class PEWPEWKNIGHT_API AEnemy : public APaperZDCharacter
{
	GENERATED_BODY()
	
private:
	/** Target Hero */
	UPROPERTY(VisibleAnywhere, Category= "Target Hero", meta = (AllowPrivateAccess = "true"))
	TWeakObjectPtr<AHero> Hero;
	
	UPROPERTY(EditDefaultsOnly, Category= "Target Hero", meta = (AllowPrivateAccess = "true"))
	TSubclassOf<AActor> HeroClass;
	
	/** Speed */
	UPROPERTY(EditAnywhere, Category= "Speed", meta = (AllowPrivateAccess = "true"))
	float Speed = 50.f;
	
	/** Limit the character's reach */
	UPROPERTY(EditAnywhere, Category= "Limit Distance Character", meta = (AllowPrivateAccess = "true"))
	float StopDistance = 10.f;
	
protected:
	virtual void BeginPlay() override;
	
	void FollowTarget();
	
	/** Check collision */
	void UpdateDirection(float MoveDirection);
	
	/** Check collision */
	UFUNCTION()
	void OverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int OtherBodyIndex, bool FromSweep, const FHitResult& SweepResult);
	
public:
	virtual void Tick(float DeltaTime) override;
};
