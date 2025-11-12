#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "TETRIS_DataTypes.h"
#include "TETRIS_CoreComponent.generated.h"

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class TETRAIS_API UTETRIS_CoreComponent : public UActorComponent
{
    GENERATED_BODY()

public:    
    UTETRIS_CoreComponent();

protected:
    virtual void BeginPlay() override;

public:    
    virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

    UFUNCTION(BlueprintCallable, Category = "TETRIS")
    FTETRIS_Decision ProcessCycle(const FTETRIS_InputData& InputData);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "TETRIS|Config")
    FTETRIS_Configuration Configuration;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "TETRIS|Runtime")
    FTETRIS_InternalState CurrentState;

private:
    FTETRIS_SensoryData ProcessSensoryData(const FTETRIS_InputData& InputData);
    FTETRIS_PatternData GeneratePatterns(const FTETRIS_SensoryData& SensoryData);
    FTETRIS_ContextData BuildContext(const FTETRIS_PatternData& Patterns);
    FTETRIS_RealityModel CreateRealityModel(const FTETRIS_ContextData& Context);
};