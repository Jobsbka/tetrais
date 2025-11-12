#pragma once

#include "CoreMinimal.h"
#include "Engine/Engine.h"
#include "TETRIS_DataTypes.generated.h"

UENUM(BlueprintType)
enum class ETETRIS_Level : uint8
{
    Sensory UMETA(DisplayName = "Sensory Processing"),
    Pattern UMETA(DisplayName = "Pattern Generation"), 
    Context UMETA(DisplayName = "Context Integration"),
    Reality UMETA(DisplayName = "Reality Modeling")
};

USTRUCT(BlueprintType)
struct FTETRIS_InputData
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadWrite)
    TMap<FString, FVector> VectorData;
    
    UPROPERTY(BlueprintReadWrite)
    TMap<FString, float> FloatData;
    
    UPROPERTY(BlueprintReadWrite)
    TMap<FString, FString> StringData;
    
    UPROPERTY(BlueprintReadWrite)
    float Timestamp = 0.0f;
};

USTRUCT(BlueprintType)
struct FTETRIS_SensoryData
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadWrite)
    TMap<FString, FTETRIS_InputData> ProcessedSenses;
    
    UPROPERTY(BlueprintReadWrite)
    float Timestamp = 0.0f;
};

USTRUCT(BlueprintType)
struct FTETRIS_PatternData
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadWrite)
    TArray<FString> DetectedPatterns;
    
    UPROPERTY(BlueprintReadWrite)
    TMap<FString, float> PatternConfidences;
    
    UPROPERTY(BlueprintReadWrite)
    float Timestamp = 0.0f;
};

USTRUCT(BlueprintType)
struct FTETRIS_ContextData
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadWrite)
    FString SituationType;
    
    UPROPERTY(BlueprintReadWrite)
    TMap<FString, float> ContextFactors;
    
    UPROPERTY(BlueprintReadWrite)
    float Timestamp = 0.0f;
};

USTRUCT(BlueprintType)
struct FTETRIS_RealityModel
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadWrite)
    FString PrimaryGoal;
    
    UPROPERTY(BlueprintReadWrite)
    TMap<FString, float> GoalParameters;
    
    UPROPERTY(BlueprintReadWrite)
    float Timestamp = 0.0f;
};

USTRUCT(BlueprintType)
struct FTETRIS_Decision
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadWrite)
    FTETRIS_RealityModel Model;
    
    UPROPERTY(BlueprintReadWrite)
    FString RecommendedAction;
    
    UPROPERTY(BlueprintReadWrite)
    float Timestamp = 0.0f;
};

USTRUCT(BlueprintType)
struct FTETRIS_Configuration
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float UpdateFrequency = 0.1f;
    
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    bool bEnableContinuousProcessing = true;
};

USTRUCT(BlueprintType)
struct FTETRIS_InternalState
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadWrite)
    FTETRIS_Decision LastDecision;
    
    UPROPERTY(BlueprintReadWrite)
    float LastUpdateTime = 0.0f;
    
    UPROPERTY(BlueprintReadWrite)
    int32 ProcessCycles = 0;
};