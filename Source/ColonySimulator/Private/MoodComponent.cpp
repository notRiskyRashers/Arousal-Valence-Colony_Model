// Fill out your copyright notice in the Description page of Project Settings.


#include "MoodComponent.h"

// Sets default values for this component's properties
UMoodComponent::UMoodComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


void UMoodComponent::NeedsCheck()
{
	switch (HungerLevel)
	{
		
		case HUNGER_LEVEL::JUST_ATE:
		 HungerLevelValue.X = 0.2;
		 HungerLevelValue.Y = 0.15;
		break;
		
		case HUNGER_LEVEL::PECKISH:
		 HungerLevelValue.X = -0.1;
		 HungerLevelValue.Y = -0.05;
		break;
		
		case HUNGER_LEVEL::HUNGRY:
		 HungerLevelValue.X = -0.3;
		 HungerLevelValue.Y = -0.1;
		break;
		
		case HUNGER_LEVEL::STARVING:
		 HungerLevelValue.X = -0.6;
		 HungerLevelValue.Y = -0.25;
		break;
	}
	
	switch (SleepinessLevel)
	{
		case SLEEPINESS_LEVEL::WELL_RESTED:
		SleepinessLevelValue.X = 0.05;
		SleepinessLevelValue.Y = 0.4;
		break;
		
		case SLEEPINESS_LEVEL::DROWSY:
		SleepinessLevelValue.X = -0.1;
		SleepinessLevelValue.Y = -0.55;
		break;
	
		case SLEEPINESS_LEVEL::EXHAUSTED:
		SleepinessLevelValue.X = -0.2;
		SleepinessLevelValue.Y = -0.8;
		break;
	}
	switch (BoredLevel)
	{
	case BOREDOM_LEVEL::STIMULATED:
		BoredLevelValue.X = 0.6;
		BoredLevelValue.Y = 0.25;
		break;
		
	case BOREDOM_LEVEL::INDIFFERENT:
		BoredLevelValue.X = 0.3;
		BoredLevelValue.Y = 0.1;
		break;
	
	case BOREDOM_LEVEL::MILD_BOREDOM:
		BoredLevelValue.X = -0.1;
		BoredLevelValue.Y = -0.0;
		break;
	case BOREDOM_LEVEL::BORED:
		BoredLevelValue.X = -0.35;
		BoredLevelValue.Y = -0.15;
		break;
	case BOREDOM_LEVEL::AGITATED:
		BoredLevelValue.X = -0.5;
		BoredLevelValue.Y = -0.25;
		break;
	}
	
	
	TargetMoodVector.X =
		FMath::Clamp
	(	BaseValence +
		SleepinessLevelValue.X +
		HungerLevelValue.X +
		BoredLevelValue.X,
		-1.0f, 1.0);
	
	TargetMoodVector.Y =
		FMath::Clamp
	(	BaseArousal +
		SleepinessLevelValue.Y +
		HungerLevelValue.Y +
		BoredLevelValue.Y, -1.0f, 1.0);
	
	/*
	//Valence
	MoodVector.X = FMath::Clamp(MoodVector.X - Hunger, -1.0f, 1.0);
	//Arousal
	MoodVector.Y = FMath::Clamp(MoodVector.Y - Hunger, -1.0f, 1.0);
	*/
}

void UMoodComponent::SetMoodType()
{
	float ClosestDist = 10000.0f;
	float CurrentDist = 0.0f;
	int ClosestIndex = 0;
	
	for (int i = 1; i < 16; i++)
	{
		CurrentDist = 
			std::hypot(AllMoods[i].MoodVector.X - CurrentMoodVector.X,
				AllMoods[i].MoodVector.Y - CurrentMoodVector.Y  );
		if (CurrentDist < ClosestDist + MoodSwitchValue)
		{
			ClosestDist = CurrentDist;
			ClosestIndex = i;
		}
	}
	
	CurrentMoodType = AllMoods[ClosestIndex].MoodType;
}

void UMoodComponent::LerpToTargetMood()
{
}

void UMoodComponent::ModifyHungerByThisAmount(float amount)
{
	Hunger += amount;
	Hunger = FMath::Clamp(Hunger, MinScore, MaxScore);
}

void UMoodComponent::setHungerLevel()
{
	if (Hunger >= 0.0 && Hunger < 0.25 )
	{
		HungerLevel = HUNGER_LEVEL::JUST_ATE;
	}
	else if (Hunger >= 0.25 && Hunger < 0.50 )
	{
		HungerLevel = HUNGER_LEVEL::PECKISH;
	}
	else if (Hunger >= 0.5 && Hunger < 0.75 )
	{
		HungerLevel = HUNGER_LEVEL::HUNGRY;
	}
	else if (Hunger >= 0.75 && Hunger < 1.00 )
	{
		HungerLevel = HUNGER_LEVEL::STARVING;
	}
}

void UMoodComponent::ModifySleepinessByThisAmount(float amount)
{
	Sleepiness += amount;
	Sleepiness= FMath::Clamp(Sleepiness, MinScore, MaxScore);
}

void UMoodComponent::setSleepinessLevel()
{
	if (Sleepiness >= 0.0 && Sleepiness < 0.45 )
	{
		SleepinessLevel = SLEEPINESS_LEVEL::WELL_RESTED;
	}
	else if (Sleepiness >= 0.45 && Sleepiness < 0.8 )
	{
		SleepinessLevel = SLEEPINESS_LEVEL::DROWSY;
	}
	else if (Sleepiness >= 0.8 && Sleepiness < 1.00 )
	{
		SleepinessLevel = SLEEPINESS_LEVEL::EXHAUSTED;
	}
}

void UMoodComponent::ModifyBoredomByThisAmount(float amount)
{
	Boredom += amount;
	Boredom = FMath::Clamp(Boredom, MinScore, MaxScore);
}

void UMoodComponent::setBoredLevel()
{
	if (Boredom >= 0.0 && Boredom < 0.2 )
	{
		BoredLevel = BOREDOM_LEVEL::STIMULATED;
	}
	else if (Boredom >= 0.2 && Boredom < 0.4 )
	{
		BoredLevel = BOREDOM_LEVEL::INDIFFERENT;
	}
	else if (Boredom >= 0.4 && Boredom < 0.6 )
	{
		BoredLevel = BOREDOM_LEVEL::MILD_BOREDOM;
	}
	else if (Boredom >= 0.6 && Boredom < 0.8 )
	{
		BoredLevel = BOREDOM_LEVEL::BORED;
	}
	else
	{
		BoredLevel = BOREDOM_LEVEL::AGITATED;
	}
}

void UMoodComponent::SetPersonalities()
{
	switch (PersonalityType)
	{
	case PERSONALITY_TYPE::NORMAL:
		TotalAttitude = FVector2D(0.0f, 0.0f);
		BaseValence = 0.0f;
		BaseArousal = 0.0f;
		break;
			
	case PERSONALITY_TYPE::OPTIMIST:
		TotalAttitude = FVector2D(0.5f, 0.2f);
		BaseValence = 0.4f;
		BaseArousal = 0.0f;
		break;
			
	case PERSONALITY_TYPE::PESSIMIST:
		TotalAttitude = FVector2D(-0.6f, -0.3);
		BaseValence = -0.2f;
		BaseArousal = 0.0f;
		break;
			
	case PERSONALITY_TYPE::HARDWORKING:
		TotalAttitude = FVector2D(0.0f, 0.6f);
		BaseValence = 0.15f;
		BaseArousal = 0.4f;
		break;
			
	case PERSONALITY_TYPE::LAZY:
		TotalAttitude = FVector2D(0.0f, -0.4f);
		BaseValence = -0.2f;
		BaseArousal = -0.45f;
		break;
			
	}
}

// Called when the game starts
void UMoodComponent::BeginPlay()
{
	Super::BeginPlay();

		
		SetPersonalities();
	// ...
	
}



// Called every frame
void UMoodComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

