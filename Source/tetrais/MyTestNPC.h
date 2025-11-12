#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "TETRIS_CoreComponent.h"
#include "MyTestNPC.generated.h"

UCLASS()
class TETRAIS_API AMyTestNPC : public APawn
{
    GENERATED_BODY()

public:
    AMyTestNPC();

protected:
    virtual void BeginPlay() override;

public:    
    virtual void Tick(float DeltaTime) override;

    // TETRIS AI компонент
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI")
    class UTETRIS_CoreComponent* TETRISComponent;

    // Сбор данных для AI
    UFUNCTION(BlueprintCallable, Category = "AI")
    FTETRIS_InputData GatherInputData();

    // Исполнение решений AI
    UFUNCTION(BlueprintCallable, Category = "AI")
    void ExecuteDecision(const FTETRIS_Decision& Decision);

private:
    void MoveToLocation(const FVector& Location);
    void PerformAction(const FString& Action);
};