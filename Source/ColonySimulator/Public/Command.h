// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "AIController.h"
#include "GameplayTagContainer.h"
#include "MoodComponent.h"
#include "Command.generated.h"

struct FNPCBrainContext;


USTRUCT(BlueprintType)
struct FNPCBrainContext
{
	GENERATED_BODY()
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	APawn* Pawn;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	float WorldTime;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	AAIController* Controller;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	UMoodComponent* MoodComponent;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnTaskFinished, UCommand*, Command, FNPCBrainContext, Context);

/**
 * 
 */
UCLASS(Abstract, BlueprintType, Blueprintable,EditInlineNew, DefaultToInstanced)
class COLONYSIMULATOR_API UCommand : public UObject
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Details")
	FText DisplayName;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Scoring")
	float Score = 0.0f;
	
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GameplayTags")
	FGameplayTagContainer TaskTags;
	/*
	UPROPERTY(EditAnywhere, Category = "Tags")
	FGameplayTagContainer BlockedTags;
	
	UPROPERTY(EditAnywhere, Category = "Commands")
	bool bCanInterupt = true;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Commands")
	int Priority = 0;
	*/
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Commands")
	bool bForceSelect = false;
	
	UFUNCTION(BlueprintNativeEvent)
	bool canRun(const FNPCBrainContext& Context)const;
	bool canRun_Implementation(const FNPCBrainContext& Context)const;
	
	UFUNCTION(BlueprintNativeEvent)
	float getScore(const FNPCBrainContext& Context)const;
	float getScore_Implementation(const FNPCBrainContext& Context)const;
	
	UFUNCTION(BlueprintNativeEvent)
	void Execute(const FNPCBrainContext& Context);
	void Execute_Implementation(const FNPCBrainContext& Context);
	
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void FinishTask(const FNPCBrainContext& Context);
	void FinishTask_Implementation(const FNPCBrainContext& Context);
	
	UFUNCTION(BlueprintNativeEvent,BlueprintCallable)
	void ModifyScores(const FNPCBrainContext& Context);
	void ModifyScores_Implementation(const FNPCBrainContext& Context);
	
	UPROPERTY(BlueprintAssignable)
	FOnTaskFinished OnTaskFinished;
	
	virtual UWorld* GetWorld() const override;
	
	UPROPERTY()
	float BaseScore = 0.0f;
	
	static constexpr float MinScore = 0.0f;
	static constexpr float MaxScore = 1.0f;
	
	UFUNCTION(BlueprintCallable)
	void ClampCurrentScore();
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Scoring")
	FVector2D TaskVA = FVector2D(0.0f, 0.0f);
	
	

private:
	UPROPERTY()
	bool bTaskFinished = false;
	
	
};
