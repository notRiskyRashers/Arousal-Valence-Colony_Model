// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Command.h"
#include "Components/ActorComponent.h"
#include "GameFramework/Actor.h"
#include "AIController.h"
#include "MoodComponent.h"
#include "ColonistBrain.generated.h"

UENUM(BlueprintType)
enum class MODE : uint8
{
	NORMAL,
	TALKING
};
USTRUCT()
struct FColonistCommandInstance
{
	GENERATED_BODY();
	
	UPROPERTY()
	UCommand* DefinitionCommand = nullptr;
	
	UPROPERTY()
	UCommand* RunTimeCommand = nullptr;
};

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class COLONYSIMULATOR_API UColonistBrain : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UColonistBrain();

	UPROPERTY(EditAnywhere, BlueprintReadWrite ,Instanced, Category = "Colonist|Tasks")
	TArray<UCommand*> CommandsList;
	
	UFUNCTION()
	void OnActiveTaskFinished(UCommand* Command, FNPCBrainContext Context);
	
	void EvaluateCommands();
	
	FNPCBrainContext BuildBrainContext();
	
	UPROPERTY(EditAnywhere, Category = "Colonist|Tasks")
	TArray<FColonistCommandInstance> Candidates;
	
	UFUNCTION(BlueprintCallable)
	float GetAttitudeModifer(FVector2D Attitude, FVector2D Task);

	UFUNCTION(BlueprintImplementableEvent)
	void EnterTalkingMode();
	
	UFUNCTION(BlueprintImplementableEvent)
	void InitiateCommunication();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	MODE currentMode = MODE::NORMAL;
	
protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

private:
	UPROPERTY(EditAnywhere, Category = "Colonist|Tasks")
	FColonistCommandInstance ActiveTask;
	
	UPROPERTY(EditAnywhere, Category = "Colonist|Tasks")
	float TaskSwitchValue = 0.15f;
	
	UPROPERTY(EditAnywhere, Category = "Colonist|Timers")
	float EvaluationInterval = 5.0f;
	
	FTimerHandle EvaluationTimerHandle;
	
	UFUNCTION()
	void StartTask(FColonistCommandInstance& Task, FNPCBrainContext& Context);
	
	UFUNCTION()
	void StopTask();
};
