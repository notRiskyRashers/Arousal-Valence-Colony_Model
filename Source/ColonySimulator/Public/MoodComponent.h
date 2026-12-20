// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include <cmath>
#include "MoodComponent.generated.h"

//Enums

UENUM( BlueprintType )
enum class MOOD_TYPE : uint8
	{
	//Low Valence High Arousal
		TENSE, FRUSTRATED, RESTLESS, ENRAGED,
	
	//Low valence Low Arousal
		GLOOMY, WORN_OUT, DEPRESSED, EXHAUSTED,
	
	//High valence High Arousal
		CONTENT, ALERT, PLEASED, JOYOUS,
	
	//High Valence Low Arousal
		CALM, RELAXED, MELLOW, ZEN
	};


UENUM(BlueprintType )
enum class PERSONALITY_TYPE : uint8
{
	NORMAL,
	OPTIMIST,
	PESSIMIST,
	HARDWORKING,
	LAZY,
	
};

UENUM( BlueprintType )
enum class HUNGER_LEVEL : uint8
{
	JUST_ATE,
	PECKISH,
	HUNGRY,
	STARVING
};
	
UENUM( BlueprintType )
enum class SLEEPINESS_LEVEL : uint8
{
	WELL_RESTED,
	DROWSY,
	EXHAUSTED
	
};

UENUM( BlueprintType )
enum class BOREDOM_LEVEL : uint8
{
	STIMULATED,
	INDIFFERENT,
	MILD_BOREDOM,
	BORED,
	AGITATED
	
};
//Structs
USTRUCT( BlueprintType )
struct FMoodType
{
	GENERATED_BODY()
	
	MOOD_TYPE MoodType;
	FVector2D MoodVector = FVector2D(0.0f, 0.0f);
};
UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class COLONYSIMULATOR_API UMoodComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UMoodComponent();
	
	//All Needs
		UPROPERTY(BlueprintReadWrite,EditAnywhere, Category = Mood)
		float Hunger = 0.0f;
		UPROPERTY(BlueprintReadWrite,EditAnywhere, Category = Mood)
		float Sleepiness = 0.0f;
		UPROPERTY(BlueprintReadWrite,EditAnywhere, Category = Mood)
		float Boredom = 0.0f;
	
	//OverallMood
	
		//Properties
		float BaseArousal = 0.0f;
		float BaseValence = 0.0f;
		float MoodSwitchValue = 0.15f;	
		//FVector2D PushDirection = FVector2D(0.0f, 0.0f);
	
		UPROPERTY(BlueprintReadWrite,EditAnywhere, Category = Mood)
		FVector2D TargetMoodVector = FVector2D(0.0f, 0.0f);
		
		UPROPERTY(BlueprintReadWrite, Category = Mood)
		FVector2D CurrentMoodVector = FVector2D(0.4f, - 0.2f);
		
		UPROPERTY(BlueprintReadWrite,EditAnywhere, Category = Mood)
		MOOD_TYPE CurrentMoodType;
		
		//Functions
		UFUNCTION( BlueprintCallable )
		void NeedsCheck();
		
		UFUNCTION( BlueprintCallable )
		void SetMoodType();
		
		UFUNCTION( BlueprintCallable, Blueprintable )
		void LerpToTargetMood();
	
	//Hunger
	
		//Properties
		UPROPERTY(BlueprintReadWrite,EditAnywhere, Category = Mood)
		HUNGER_LEVEL HungerLevel;
		
		FVector2D HungerLevelValue = FVector2D(0.0f, 0.0f);
		
		//Functions
		UFUNCTION( BlueprintCallable )
		void ModifyHungerByThisAmount(float amount);
		
		UFUNCTION( BlueprintCallable )
		void setHungerLevel();
	
		UPROPERTY(BlueprintReadWrite, Category = Mood)
		double TraitHungerModifier = 1;
	
	//Sleepiness
	
		//Properties
		UPROPERTY(BlueprintReadWrite, Category = Mood)
		SLEEPINESS_LEVEL SleepinessLevel;
		
		FVector2D SleepinessLevelValue = FVector2D(0.0f, 0.0f);
		
		//Functions
		UFUNCTION( BlueprintCallable )
		void ModifySleepinessByThisAmount(float amount);
		
		UFUNCTION( BlueprintCallable )
		void setSleepinessLevel();
	
	//Boredom
	
		//Properties
		UPROPERTY(BlueprintReadWrite, Category = Mood)
		BOREDOM_LEVEL BoredLevel;
		FVector2D BoredLevelValue = FVector2D(0.0f, 0.0f);
		
	//Functions
	UFUNCTION( BlueprintCallable )
	void ModifyBoredomByThisAmount(float amount);
	
	UFUNCTION( BlueprintCallable )
	void setBoredLevel();
	
	
	//other
	static constexpr float MinScore = 0.0f;
	static constexpr float MaxScore = 1.0f;
	
	FMoodType AllMoods[16] = 
		{
		//Top-Left Quadrant Low Valence High Arousal
		{MOOD_TYPE::TENSE, FVector2D(- 0.25f, 0.25f),},
		{MOOD_TYPE::FRUSTRATED, FVector2D(- 0.75f,  0.25f),},
		{MOOD_TYPE::RESTLESS, FVector2D(-0.25f, 0.75f),},
		{MOOD_TYPE::ENRAGED, FVector2D(-0.85f, 0.85f),},
		
		//Bottom-Left Quadrant Low Valence Low Arousal
		{MOOD_TYPE::GLOOMY, FVector2D(-0.25f, -0.25f),},
		{MOOD_TYPE::WORN_OUT, FVector2D(-0.25f, -0.75f),},
		{MOOD_TYPE::DEPRESSED, FVector2D(-0.75f, -0.25f),},
		{MOOD_TYPE::EXHAUSTED, FVector2D(-0.85f, -0.85f),},
		
		//Upper-Right Quadrant High Valence High Arousal
		{MOOD_TYPE::CONTENT, FVector2D(0.25f, 0.25f),},
		{MOOD_TYPE::ALERT, FVector2D(0.25f, 0.75f),},
		{MOOD_TYPE::PLEASED, FVector2D(0.75f, 0.25f),},
		{MOOD_TYPE::JOYOUS, FVector2D(0.85f, 0.85f),},
		
		//Bottom-Right Quadrant High Valence Low Arousal
		{MOOD_TYPE::CALM, FVector2D(0.25f, -0.25f),},
		{MOOD_TYPE::MELLOW, FVector2D(0.25f, -0.75f),},
		{MOOD_TYPE::RELAXED, FVector2D(0.75f, -0.25f),},
		{MOOD_TYPE::ZEN, FVector2D(0.85f, -0.85f),},
		};
	
	//Attitude/Traits
	UPROPERTY(BlueprintReadOnly, Category = Mood)
	FVector2D  TotalAttitude = FVector2D(0.0f, 0.0f);
	
	//Personality 
	
		// Properties
		UPROPERTY(BlueprintReadWrite,EditAnywhere, Category = Mood)
		PERSONALITY_TYPE PersonalityType;
		
		//Functions
		void SetPersonalities();
	
protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

		
};
