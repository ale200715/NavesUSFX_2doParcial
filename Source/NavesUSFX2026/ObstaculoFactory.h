#pragma once
#include "CoreMinimal.h"
#include "Bloque.h"
#include "BloqueMetalico.h"
#include "BloqueMadera.h"
#include "BloqueConcreto.h"
#include "Engine/Engine.h"

// Tipos de obstáculo disponibles
enum class ETipoBloque : uint8
{
    Metalico,
    Madera,
    Concreto
};

// ============================================================
// PASO 2 y 3: CREADOR BASE con Factory Method
// ============================================================
class CObstaculoFactory
{
public:
    virtual ~CObstaculoFactory() {}

    // Operación principal — nunca la tocan las subclases
    ABloque* CrearYMostrar(UWorld* World, const FVector& Ubicacion)
    {
        // PASO 3: usa el Factory Method en lugar del constructor directo
        ABloque* NuevoBloque = CrearBloque(World, Ubicacion);

        if (NuevoBloque && GEngine)
        {
            GEngine->AddOnScreenDebugMessage(-1, 4.f, FColor::Cyan,
                FString::Printf(TEXT("ObstaculoFactory → %s creado en %s"),
                    *NuevoBloque->ObtenerTipoBloque(),
                    *Ubicacion.ToString()));
        }

        return NuevoBloque;
    }

    // PASO 2: Factory Method base — el switch "desagradable" del paso 3
    // PASO 6: Lo dejamos virtual para que las subclases lo sobreescriban
    virtual ABloque* CrearBloque(UWorld* World, const FVector& Ubicacion)
    {
        // Comportamiento por defecto: crea bloque metálico
        if (!World) return nullptr;
        FActorSpawnParameters Params;
        return World->SpawnActor<ABloqueMetalico>(
            ABloqueMetalico::StaticClass(), Ubicacion, FRotator::ZeroRotator, Params);
    }
};

// ============================================================
// PASO 4: Subclases que sobreescriben el Factory Method
// ============================================================
class CFactoryBloqueMetalico : public CObstaculoFactory
{
public:
    ABloque* CrearBloque(UWorld* World, const FVector& Ubicacion) override
    {
        if (!World) return nullptr;
        FActorSpawnParameters Params;
        return World->SpawnActor<ABloqueMetalico>(
            ABloqueMetalico::StaticClass(), Ubicacion, FRotator::ZeroRotator, Params);
    }
};

class CFactoryBloqueMadera : public CObstaculoFactory
{
public:
    ABloque* CrearBloque(UWorld* World, const FVector& Ubicacion) override
    {
        if (!World) return nullptr;
        FActorSpawnParameters Params;
        return World->SpawnActor<ABloqueMadera>(
            ABloqueMadera::StaticClass(), Ubicacion, FRotator::ZeroRotator, Params);
    }
};

class CFactoryBloqueConcreto : public CObstaculoFactory
{
public:
    ABloque* CrearBloque(UWorld* World, const FVector& Ubicacion) override
    {
        if (!World) return nullptr;
        FActorSpawnParameters Params;
        return World->SpawnActor<ABloqueConcreto>(
            ABloqueConcreto::StaticClass(), Ubicacion, FRotator::ZeroRotator, Params);
    }
};
