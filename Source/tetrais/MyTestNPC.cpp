#include "MyTestNPC.h"
#include "TETRIS_CoreComponent.h"
#include "Kismet/GameplayStatics.h"

AMyTestNPC::AMyTestNPC()
{
    PrimaryActorTick.bCanEverTick = true;
    
    // Создаем TETRIS компонент
    TETRISComponent = CreateDefaultSubobject<UTETRIS_CoreComponent>(TEXT("TETRISComponent"));
}

void AMyTestNPC::BeginPlay()
{
    Super::BeginPlay();
}

void AMyTestNPC::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    // Собираем данные и обрабатываем через TETRIS
    FTETRIS_InputData InputData = GatherInputData();
    FTETRIS_Decision Decision = TETRISComponent->ProcessCycle(InputData);
    ExecuteDecision(Decision);

    // Визуальная отладка
    FString CurrentGoal = Decision.Model.PrimaryGoal;
    float Confidence = Decision.Model.GoalParameters.Contains("Confidence") ?
        Decision.Model.GoalParameters["Confidence"] : 0.0f;

    // Цвет текста в зависимости от состояния
    FColor TextColor = FColor::Green;
    if (CurrentGoal == "Combat") TextColor = FColor::Red;
    else if (CurrentGoal == "Investigate") TextColor = FColor::Yellow;

    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(
            -1,
            0.1f,
            TextColor,
            FString::Printf(TEXT("TETRIS AI - Goal: %s (Confidence: %.2f)"),
                *CurrentGoal, Confidence)
        );
    }

    // Визуализация дистанции до игрока
    APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(this, 0);
    if (PlayerPawn)
    {
        float Distance = FVector::Distance(GetActorLocation(), PlayerPawn->GetActorLocation());
        GEngine->AddOnScreenDebugMessage(
            -1,
            0.1f,
            FColor::Cyan,
            FString::Printf(TEXT("Distance to player: %.2f"), Distance)
        );
    }
}

FTETRIS_InputData AMyTestNPC::GatherInputData()
{
    FTETRIS_InputData InputData;
    InputData.Timestamp = GetWorld()->GetTimeSeconds();
    
    // Позиция NPC
    InputData.VectorData.Add("MyPosition", GetActorLocation());
    
    // Поиск игрока
    APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(this, 0);
    if (PlayerPawn)
    {
        InputData.VectorData.Add("PlayerPosition", PlayerPawn->GetActorLocation());
        
        float Distance = FVector::Distance(GetActorLocation(), PlayerPawn->GetActorLocation());
        InputData.FloatData.Add("PlayerDistance", Distance);
    }
    
    return InputData;
}

void AMyTestNPC::ExecuteDecision(const FTETRIS_Decision& Decision)
{
    FString Goal = Decision.Model.PrimaryGoal;
    FString Action = Decision.RecommendedAction;

    UE_LOG(LogTemp, Warning, TEXT("Executing Decision - Goal: %s, Action: %s"), *Goal, *Action);

    if (Goal == "Combat")
    {
        // Логика атаки - двигаемся к игроку
        APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(this, 0);
        if (PlayerPawn)
        {
            MoveToLocation(PlayerPawn->GetActorLocation());
        }
        PerformAction("Attack");
    }
    else if (Goal == "Investigate")
    {
        // Логика исследования - двигаемся в сторону игрока, но не атакуем
        APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(this, 0);
        if (PlayerPawn)
        {
            FVector ToPlayer = PlayerPawn->GetActorLocation() - GetActorLocation();
            FVector InvestigatePoint = GetActorLocation() + ToPlayer.GetSafeNormal() * 300.0f;
            MoveToLocation(InvestigatePoint);
        }
        PerformAction("Investigate");
    }
    else if (Goal == "Patrol")
    {
        // Логика патрулирования - двигаемся к случайной точке
        FVector RandomPoint = GetActorLocation() + FVector(
            FMath::RandRange(-500, 500),
            FMath::RandRange(-500, 500),
            0
        );
        MoveToLocation(RandomPoint);
        PerformAction("Patrol");
    }
    else
    {
        PerformAction("Idle");
    }
}

void AMyTestNPC::MoveToLocation(const FVector& Location)
{
    // Базовая реализация движения
    SetActorLocation(FMath::VInterpTo(GetActorLocation(), Location, GetWorld()->GetDeltaSeconds(), 2.0f));
}

void AMyTestNPC::PerformAction(const FString& Action)
{
    UE_LOG(LogTemp, Warning, TEXT("NPC Action: %s"), *Action);
}