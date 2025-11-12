#include "TETRIS_CoreComponent.h"
#include "Kismet/GameplayStatics.h"

UTETRIS_CoreComponent::UTETRIS_CoreComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
}

void UTETRIS_CoreComponent::BeginPlay()
{
    Super::BeginPlay();
    CurrentState.LastUpdateTime = GetWorld()->GetTimeSeconds();
}

void UTETRIS_CoreComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

    if (Configuration.bEnableContinuousProcessing)
    {
        float CurrentTime = GetWorld()->GetTimeSeconds();
        if (CurrentTime - CurrentState.LastUpdateTime >= Configuration.UpdateFrequency)
        {
            FTETRIS_InputData InputData;
            InputData.Timestamp = CurrentTime;
            ProcessCycle(InputData);
            CurrentState.LastUpdateTime = CurrentTime;
        }
    }
}

FTETRIS_Decision UTETRIS_CoreComponent::ProcessCycle(const FTETRIS_InputData& InputData)
{
    FTETRIS_SensoryData SensoryData = ProcessSensoryData(InputData);
    FTETRIS_PatternData Patterns = GeneratePatterns(SensoryData);
    FTETRIS_ContextData Context = BuildContext(Patterns);
    FTETRIS_RealityModel RealityModel = CreateRealityModel(Context);
    
    FTETRIS_Decision Decision;
    Decision.Model = RealityModel;
    Decision.Timestamp = GetWorld()->GetTimeSeconds();
    
    if (RealityModel.PrimaryGoal == "Combat")
    {
        Decision.RecommendedAction = "Attack";
    }
    else if (RealityModel.PrimaryGoal == "Patrol")
    {
        Decision.RecommendedAction = "Move";
    }
    else
    {
        Decision.RecommendedAction = "Idle";
    }
    
    CurrentState.LastDecision = Decision;
    CurrentState.ProcessCycles++;
    
    return Decision;
}

FTETRIS_SensoryData UTETRIS_CoreComponent::ProcessSensoryData(const FTETRIS_InputData& InputData)
{
    FTETRIS_SensoryData SensoryData;
    SensoryData.Timestamp = InputData.Timestamp;
    SensoryData.ProcessedSenses.Add("Default", InputData);
    return SensoryData;
}

FTETRIS_PatternData UTETRIS_CoreComponent::GeneratePatterns(const FTETRIS_SensoryData& SensoryData)
{
    FTETRIS_PatternData PatternData;
    PatternData.Timestamp = SensoryData.Timestamp;

    for (const auto& SensePair : SensoryData.ProcessedSenses)
    {
        const FTETRIS_InputData& SenseData = SensePair.Value;

        // Проверяем наличие данных об игроке и расстоянии
        if (SenseData.VectorData.Contains("PlayerPosition") && SenseData.FloatData.Contains("PlayerDistance"))
        {
            FVector PlayerPosition = SenseData.VectorData["PlayerPosition"];
            float PlayerDistance = SenseData.FloatData["PlayerDistance"];

            // Добавляем отладочную информацию
            UE_LOG(LogTemp, Warning, TEXT("Player distance: %.2f"), PlayerDistance);

            // Определяем паттерны на основе расстояния
            if (PlayerDistance < 500.0f)
            {
                PatternData.DetectedPatterns.Add("PlayerVeryClose");
                PatternData.PatternConfidences.Add("PlayerVeryClose", 0.95f);
            }
            else if (PlayerDistance < 1500.0f)
            {
                PatternData.DetectedPatterns.Add("PlayerNearby");
                PatternData.PatternConfidences.Add("PlayerNearby", 0.8f);
            }
            else
            {
                PatternData.DetectedPatterns.Add("PlayerFarAway");
                PatternData.PatternConfidences.Add("PlayerFarAway", 0.9f);
            }
        }
        else
        {
            PatternData.DetectedPatterns.Add("NoPlayerDetected");
            PatternData.PatternConfidences.Add("NoPlayerDetected", 0.9f);
        }
    }

    return PatternData;
}

FTETRIS_ContextData UTETRIS_CoreComponent::BuildContext(const FTETRIS_PatternData& Patterns)
{
    FTETRIS_ContextData ContextData;
    ContextData.Timestamp = Patterns.Timestamp;

    // Определяем ситуацию на основе паттернов
    if (Patterns.DetectedPatterns.Contains("PlayerVeryClose"))
    {
        ContextData.SituationType = "Combat";
        ContextData.ContextFactors.Add("ThreatLevel", 0.95f);
        ContextData.ContextFactors.Add("Urgency", 0.9f);
    }
    else if (Patterns.DetectedPatterns.Contains("PlayerNearby"))
    {
        ContextData.SituationType = "Alert";
        ContextData.ContextFactors.Add("ThreatLevel", 0.6f);
        ContextData.ContextFactors.Add("Urgency", 0.5f);
    }
    else if (Patterns.DetectedPatterns.Contains("PlayerFarAway"))
    {
        ContextData.SituationType = "Normal";
        ContextData.ContextFactors.Add("ThreatLevel", 0.1f);
        ContextData.ContextFactors.Add("Urgency", 0.2f);
    }
    else
    {
        ContextData.SituationType = "Idle";
        ContextData.ContextFactors.Add("ThreatLevel", 0.0f);
        ContextData.ContextFactors.Add("Urgency", 0.1f);
    }

    UE_LOG(LogTemp, Warning, TEXT("Context: %s, Threat: %.2f"),
        *ContextData.SituationType, ContextData.ContextFactors["ThreatLevel"]);

    return ContextData;
}

FTETRIS_RealityModel UTETRIS_CoreComponent::CreateRealityModel(const FTETRIS_ContextData& Context)
{
    FTETRIS_RealityModel Model;
    Model.Timestamp = Context.Timestamp;

    // Определяем цель на основе контекста
    if (Context.SituationType == "Combat")
    {
        Model.PrimaryGoal = "Combat";
        Model.GoalParameters.Add("Aggression", 0.9f);
        Model.GoalParameters.Add("Confidence", 0.8f);
    }
    else if (Context.SituationType == "Alert")
    {
        Model.PrimaryGoal = "Investigate";
        Model.GoalParameters.Add("Aggression", 0.4f);
        Model.GoalParameters.Add("Confidence", 0.6f);
    }
    else
    {
        Model.PrimaryGoal = "Patrol";
        Model.GoalParameters.Add("Aggression", 0.1f);
        Model.GoalParameters.Add("Confidence", 0.5f);
    }

    UE_LOG(LogTemp, Warning, TEXT("Reality Model: %s"), *Model.PrimaryGoal);

    return Model;
}