// Copyright Epic Games, Inc. All Rights Reserved.

#include "NavesUSFX2026GameMode.h"
#include "NavesUSFX2026Pawn.h"
#include "GeneradorLaberinto.h"
#include "Engine/World.h"
#include "Bloque.h"
#include "Bonus.h" // Agrega esta l�nea al inicio del archivo para incluir la definici�n completa de ABonus
#include "ArmaFactory.h"
#include "Kismet/GameplayStatics.h"
#include "EnemigoAnimal.h"


ANavesUSFX2026GameMode::ANavesUSFX2026GameMode()
{
    PrimaryActorTick.bCanEverTick = true;
	// set default pawn class to our character class
	DefaultPawnClass = ANavesUSFX2026Pawn::StaticClass();
    GeneradorLaberintoInstancia = CreateDefaultSubobject<AGeneradorLaberinto>(TEXT("GeneradorLaberinto"));

    //GeneradorLaberintoClass = AGeneradorLaberinto::StaticClass();
}

void ANavesUSFX2026GameMode::BeginPlay()
{
    Super::BeginPlay();
    // Usamos timer para esperar un frame antes de equipar
    GetWorldTimerManager().SetTimerForNextTick(this,
        &ANavesUSFX2026GameMode::EquiparArmaInicial);
    // 1. Buscamos a la nave del jugador en el mapa
    ANavesUSFX2026Pawn* Jugador = Cast<ANavesUSFX2026Pawn>(UGameplayStatics::GetPlayerPawn(GetWorld(), 0));

    if (Jugador)
    {
        // 2. Mediante el GameMode le asignamos el Arma Normal al empezar
        GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, TEXT("GameMode: Equipando Arma Normal a la nave."));
        Jugador->SetArma(new CArmaNormal());

        // 3. Si quisieras probar el misil, descomentas esta línea y comentas la de arriba:
        // Jugador->SetArma(new CArmaMisil());
    }

}

void ANavesUSFX2026GameMode::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

    TiempoAcumuladoObstaculos += DeltaTime;

    if (TiempoAcumuladoObstaculos >= IntervaloSpawnObstaculos)
    {
        TiempoAcumuladoObstaculos = 0.f;
        SpawnObstaculoAleatorio();
    }

}

void ANavesUSFX2026GameMode::EquiparArmaInicial()
{
    ANavesUSFX2026Pawn* Jugador = Cast<ANavesUSFX2026Pawn>(
        UGameplayStatics::GetPlayerPawn(GetWorld(), 0));

    if (Jugador)
    {
        GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green,
            TEXT("GameMode: Equipando Arma Normal a la nave."));
        Jugador->SetArma(new CArmaNormal());
    }
    else
    {
        GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red,
            TEXT("GameMode: ERROR - No se encontro el jugador."));
    }
}


void ANavesUSFX2026GameMode::SpawnObstaculoAleatorio()
{
    // Posición aleatoria en el área de juego
    FVector Ubicacion(
        FMath::RandRange(-RadioSpawn, RadioSpawn), FMath::RandRange(-RadioSpawn, RadioSpawn),200.f
    );

    // El GameMode elige la fábrica — no sabe qué bloque concreto se creará
    int32 Tipo = FMath::RandRange(0, 2);
    CObstaculoFactory* Factory = nullptr;

    switch (Tipo)
    {
    case 0: Factory = new CFactoryBloqueMetalico(); break;
    case 1: Factory = new CFactoryBloqueMadera();   break;
    case 2: Factory = new CFactoryBloqueConcreto(); break;
    }

    if (Factory)
    {
        Factory->CrearYMostrar(GetWorld(), Ubicacion);
        delete Factory;
        Factory = nullptr;
    }
}
