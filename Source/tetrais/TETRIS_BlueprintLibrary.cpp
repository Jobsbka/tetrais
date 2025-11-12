#include "TETRIS_BlueprintLibrary.h"
#include "TETRIS_CoreComponent.h"

FTETRIS_InputData UTETRIS_BlueprintLibrary::MakeInputData()
{
    FTETRIS_InputData Data;
    Data.Timestamp = 0.0f;
    return Data;
}

void UTETRIS_BlueprintLibrary::AddVectorToInputData(FTETRIS_InputData& Data, const FString& Key, const FVector& Value)
{
    Data.VectorData.Add(Key, Value);
}

void UTETRIS_BlueprintLibrary::AddFloatToInputData(FTETRIS_InputData& Data, const FString& Key, float Value)
{
    Data.FloatData.Add(Key, Value);
}

void UTETRIS_BlueprintLibrary::AddStringToInputData(FTETRIS_InputData& Data, const FString& Key, const FString& Value)
{
    Data.StringData.Add(Key, Value);
}

FString UTETRIS_BlueprintLibrary::GetCurrentGoal(const UTETRIS_CoreComponent* AIComponent)
{
    return AIComponent ? AIComponent->CurrentState.LastDecision.Model.PrimaryGoal : "None";
}

float UTETRIS_BlueprintLibrary::GetDecisionConfidence(const UTETRIS_CoreComponent* AIComponent)
{
    if (!AIComponent) return 0.0f;
    
    const auto& GoalParams = AIComponent->CurrentState.LastDecision.Model.GoalParameters;
    if (GoalParams.Contains("Aggression"))
    {
        return GoalParams["Aggression"];
    }
    
    return 0.5f;
}