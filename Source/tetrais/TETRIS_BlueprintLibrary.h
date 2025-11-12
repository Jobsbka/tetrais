#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "TETRIS_DataTypes.h"
#include "TETRIS_BlueprintLibrary.generated.h"

UCLASS()
class TETRAIS_API UTETRIS_BlueprintLibrary : public UBlueprintFunctionLibrary
{
    GENERATED_BODY()

public:
    // Создание входных данных
    UFUNCTION(BlueprintCallable, Category = "TETRIS|Data")
    static FTETRIS_InputData MakeInputData();
    
    // Добавление данных разных типов
    UFUNCTION(BlueprintCallable, Category = "TETRIS|Data")
    static void AddVectorToInputData(UPARAM(ref) FTETRIS_InputData& Data, const FString& Key, const FVector& Value);
    
    UFUNCTION(BlueprintCallable, Category = "TETRIS|Data")
    static void AddFloatToInputData(UPARAM(ref) FTETRIS_InputData& Data, const FString& Key, float Value);
    
    UFUNCTION(BlueprintCallable, Category = "TETRIS|Data")
    static void AddStringToInputData(UPARAM(ref) FTETRIS_InputData& Data, const FString& Key, const FString& Value);
    
    // Анализ решений
    UFUNCTION(BlueprintCallable, Category = "TETRIS|Analysis")
    static FString GetCurrentGoal(const UTETRIS_CoreComponent* AIComponent);
    
    UFUNCTION(BlueprintCallable, Category = "TETRIS|Analysis")
    static float GetDecisionConfidence(const UTETRIS_CoreComponent* AIComponent);
};