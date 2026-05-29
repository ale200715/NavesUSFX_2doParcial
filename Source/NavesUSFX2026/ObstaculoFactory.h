#pragma once
#include "CoreMinimal.h"
#include "Bloque.h"
#include "BloqueMetalico.h"
#include "BloqueMadera.h"
#include "BloqueConcreto.h"
#include "Engine/Engine.h"

enum class ETipoBloque : uint8
{
    Metalico,
    Madera,
    Concreto
};

class CObstaculoFactory
{
public:
    virtual ~CObstaculoFactory() {}

    ABloque* CrearYMostrar(UWorld* World, const FVector& Ubicacion)
    {
        ABloque* NuevoBloque = CrearBloque(World, Ubicacion);

        if (NuevoBloque && GEngine)
        {
            GEngine->AddOnScreenDebugMessage(-1, 4.f, FColor::Cyan, FString::Printf(TEXT("ObstaculoFactory → %s creado en %s"), *NuevoBloque->ObtenerTipoBloque(), *Ubicacion.ToString()));
        }

        return NuevoBloque;
    }

    virtual ABloque* CrearBloque(UWorld* World, const FVector& Ubicacion)
    {
        if (!World) return nullptr;
        FActorSpawnParameters Params;
        return World->SpawnActor<ABloqueMetalico>( ABloqueMetalico::StaticClass(), Ubicacion, FRotator::ZeroRotator, Params);
    }
};

class CFactoryBloqueMetalico : public CObstaculoFactory
{
public:
    ABloque* CrearBloque(UWorld* World, const FVector& Ubicacion) override
    {
        if (!World) return nullptr;
        FActorSpawnParameters Params;
        return World->SpawnActor<ABloqueMetalico>( ABloqueMetalico::StaticClass(), Ubicacion, FRotator::ZeroRotator, Params);
    }
};

class CFactoryBloqueMadera : public CObstaculoFactory
{
public:
    ABloque* CrearBloque(UWorld* World, const FVector& Ubicacion) override
    {
        if (!World) return nullptr;
        FActorSpawnParameters Params;
        return World->SpawnActor<ABloqueMadera>( ABloqueMadera::StaticClass(), Ubicacion, FRotator::ZeroRotator, Params);
    }
};

class CFactoryBloqueConcreto : public CObstaculoFactory
{
public:
    ABloque* CrearBloque(UWorld* World, const FVector& Ubicacion) override
    {
        if (!World) return nullptr;
        FActorSpawnParameters Params;
        return World->SpawnActor<ABloqueConcreto>(  ABloqueConcreto::StaticClass(), Ubicacion, FRotator::ZeroRotator, Params);
    }
};
