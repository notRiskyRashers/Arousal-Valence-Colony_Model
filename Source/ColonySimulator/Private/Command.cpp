// Fill out your copyright notice in the Description page of Project Settings.


#include "Command.h"


bool UCommand::canRun_Implementation(const FNPCBrainContext& Context) const
{
	
	return true;
}

float UCommand::getScore_Implementation(const FNPCBrainContext& Context) const
{
	return Score;
}

void UCommand::Execute_Implementation(const FNPCBrainContext& Context) 
{
}


void UCommand::FinishTask_Implementation(const FNPCBrainContext& Context) 
{
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(
			-1,          // Key: Use -1 to prevent overriding previous messages
			5.0f,        // Duration: Time to stay on screen (in seconds)
			FColor::Red, // Color: Text color
			TEXT("TaskFinished") // Message: Must be wrapped in the TEXT() macro
		);
	}
	if (bTaskFinished)
		return;
	
	bTaskFinished = true;
	
	OnTaskFinished.Broadcast(this, Context);
}

void UCommand::ModifyScores_Implementation(const FNPCBrainContext& Context)
{
}


UWorld* UCommand::GetWorld() const
{
	if (HasAllFlags(RF_ClassDefaultObject))
	{
		return nullptr;
	}
	
	UObject* Outer = GetOuter();
	
	while (Outer)
	{
		UWorld* World = Outer->GetWorld();
		if (World)
		{
			return World;
		}
		Outer = Outer->GetOuter();
	}
	
	return nullptr;
}

void UCommand::ClampCurrentScore()
{
	Score = FMath::Clamp(Score, MinScore, MaxScore);
}

