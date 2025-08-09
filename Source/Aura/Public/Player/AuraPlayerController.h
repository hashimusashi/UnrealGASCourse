// Copyright Greg Hennessey

#pragma once
#include "GameplayTagContainer.h"

#include "AuraPlayerController.generated.h"

class UAuraInputConfig;
//Forward declarations
class UInputMappingContext;
class UInputAction;
struct FInputActionValue;
class IEnemyInterface;
class UAuraAbilitySystemComponent;
class USplineComponent;

/**
 * 
 */
UCLASS()
class AURA_API AAuraPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	AAuraPlayerController();
	virtual void PlayerTick(float DeltaTime) override;

protected:
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;

private:
	UPROPERTY(EditAnywhere, Category="Input")
	TObjectPtr<UInputMappingContext> AuraContext;	

	UPROPERTY(EditAnywhere, Category="Input")
	TObjectPtr<UInputAction> MoveAction;

	void Move(const FInputActionValue& InputActionValue);

	void CursorTrace();

	TScriptInterface<IEnemyInterface> LastActor;
	TScriptInterface<IEnemyInterface> ThisActor;

	FHitResult CursorHit;

	void AbilityInputTagPressed(FGameplayTag InputTag);
	void AbilityInputTagReleased(FGameplayTag InputTag);
	void AbilityInputTagHeld(FGameplayTag InputTag);

	UPROPERTY(EditDefaultsOnly, Category="Input")
	TObjectPtr<UAuraInputConfig> InputConfig;

	UPROPERTY()
	TObjectPtr<UAuraAbilitySystemComponent> AuraAbilitySystemComponent;

	UAuraAbilitySystemComponent* GetASC();

	//Movement Vars
	//The clicked destination a player wants to move to
	FVector CachedDestination = FVector::ZeroVector;
	
	//The amount of time the mouse cursor is held down for
	float FollowTime = 0.f;

	//How long a short press is considered for
	float ShortPressThreshold = 0.5f;

	//Is the player autorunning?
	bool bAutorunning = false;

	//The distance we want to stop autorunning next to destination
	float AutorunAcceptanceRadius = 50.f;

	//Movement spline
	TObjectPtr<USplineComponent> Spline;

	//Are we targeting something? Therefore should we move or attack?
	bool bTargeting = false;

	void Autorun();
};
