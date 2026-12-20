// Fill out your copyright notice in the Description page of Project Settings.


#include "ColonistBrain.h"

#include <cmath>

// Sets default values for this component's properties
UColonistBrain::UColonistBrain()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}

void UColonistBrain::OnActiveTaskFinished(UCommand* Command, FNPCBrainContext Context)
{
	ActiveTask = FColonistCommandInstance();
	EvaluateCommands();
	
}

void UColonistBrain::EvaluateCommands()
{
	
	switch (currentMode)
	{
	case MODE::TALKING:
		break;
		
	case MODE::NORMAL:
		if (!GetWorld())
		{
			return;
		}
		/*
		if (GEngine)
		{
			// Parameters: Key (-1 to add a new line), Duration (in seconds), Color, Message
			GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Yellow, "Running Evaluate ");
		}*/
		FNPCBrainContext context = BuildBrainContext();
		UCommand* BestCommand = nullptr;
		float BestScore = -FLT_MAX;
		for (UCommand* Command : CommandsList)
		{
			if (!IsValid(Command))
			{
				continue;
			}

			if (Command->bForceSelect == true)
			{
				BestCommand = Command;
			}
			else
			{
				Command->ClampCurrentScore();

				const float RawScore = Command->getScore(context);

				float AttitudeModifier = GetAttitudeModifer(
					context.MoodComponent->TotalAttitude,
					Command->TaskVA);

				const float FinalScore = RawScore * AttitudeModifier;
				if (FinalScore > BestScore)
				{
					BestScore = FinalScore;
					BestCommand = Command;
				}
			}
		}
		if (!BestCommand)
		{
			return;
		}


		FColonistCommandInstance BestOption;
		BestOption.DefinitionCommand = BestCommand;

		if (!ActiveTask.DefinitionCommand)
		{
			StartTask(BestOption, context);
			return;
		}

		if (ActiveTask.DefinitionCommand == BestCommand)
		{
			return;
		}

		float CurrentModifier = GetAttitudeModifer(
			context.MoodComponent->TotalAttitude,
			ActiveTask.DefinitionCommand->TaskVA);


		float CurrentScore = ActiveTask.DefinitionCommand->getScore(context) * CurrentModifier;

		if (BestScore > CurrentScore + TaskSwitchValue)
		{
			StopTask();

			StartTask(BestOption, context);
		}
		break;
	}
}

FNPCBrainContext UColonistBrain::BuildBrainContext()
{
	FNPCBrainContext Context;
	
	Context.Pawn = Cast<APawn>(GetOwner());
	
	Context.WorldTime = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.0f;
	
	AActor* OwnerActor = GetOwner();

	if (APawn* OwningPawn = Cast<APawn>(OwnerActor))
	{
		if (AAIController* AIController = Cast<AAIController>(OwningPawn->GetController()))
		{
			Context.Controller = AIController;
		}
	}
	
	if (APawn* OwningPawn = Cast<APawn>(OwnerActor))
	{
		UMoodComponent* MoodComp = OwningPawn->FindComponentByClass<UMoodComponent>();
		if (!MoodComp)
		{
			if (GEngine)
			{
				GEngine->AddOnScreenDebugMessage(
					-1,          // Key: -1 prints a new line. Use a specific number (like 1) to overwrite/update the same line.
					5.0f,        // Duration: How long to display the message in seconds
					FColor::Cyan,// Color: The color of the text
					TEXT("No Mood comp found") // Message: Must be wrapped in the TEXT() macro
				);
			}
		}
		else
		{
			
			{
				Context.MoodComponent = MoodComp;
			}
		}
	}
	
	return Context;
}


float UColonistBrain::GetAttitudeModifer(FVector2D Attitude, FVector2D Task)
{
	float attitudeModifer = 
		std::hypot(Attitude.X - Task.X, Attitude.Y - Task.Y);
	attitudeModifer = 2.82 - attitudeModifer;
	return attitudeModifer;
}

// Called when the game starts
void UColonistBrain::BeginPlay()
{
	Super::BeginPlay();
		
	GetWorld()->GetTimerManager().SetTimer(
		EvaluationTimerHandle,
		this,
		&UColonistBrain::EvaluateCommands,
		EvaluationInterval,
		true
		);
	
	EvaluateCommands();
}


// Called every frame
void UColonistBrain::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UColonistBrain::StartTask(FColonistCommandInstance& Task, FNPCBrainContext& Context)
{
	UCommand* Runtime = DuplicateObject(Task.DefinitionCommand, this);
	Runtime->OnTaskFinished.AddDynamic(this, &UColonistBrain::OnActiveTaskFinished);

	ActiveTask.DefinitionCommand = Task.DefinitionCommand;
	ActiveTask.RunTimeCommand = Runtime;

	Runtime->Execute(Context);
}

void UColonistBrain::StopTask()
{
	if (IsValid(ActiveTask.RunTimeCommand))
	{
		ActiveTask.RunTimeCommand->OnTaskFinished.RemoveDynamic(this, &UColonistBrain::OnActiveTaskFinished);
		ActiveTask.RunTimeCommand->FinishTask(BuildBrainContext());
	}
	ActiveTask = FColonistCommandInstance();
}



