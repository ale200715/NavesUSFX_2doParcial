// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "ObstaculoFactory.h" 
#include "NavesUSFX2026GameMode.generated.h"

class ABonus;
class AGeneradorLaberinto;

UCLASS(MinimalAPI)
class ANavesUSFX2026GameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ANavesUSFX2026GameMode();


protected:
	virtual void BeginPlay() override;

	//UPROPERTY(EditAnywhere, Category = "Laberinto")
	//TSubclassOf<AGeneradorLaberinto> GeneradorLaberintoClass;

	//UPROPERTY(VisibleAnywhere, Category = "Laberinto")
	AGeneradorLaberinto* GeneradorLaberintoInstancia;

	ABonus* BonusInstancia;

public:
	virtual void Tick(float DeltaTime) override;
private:
	void EquiparArmaInicial();

	float TiempoAcumuladoObstaculos = 0.f;
	float IntervaloSpawnObstaculos = 4.f;
	float RadioSpawn = 1500.f;

	void SpawnObstaculoAleatorio();
	
};



