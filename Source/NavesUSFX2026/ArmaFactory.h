#pragma once
#include "CoreMinimal.h"
#include "AProyectilNormal.h"  
#include "AProyectilMisil.h"
#include "Engine/Engine.h" 

class CArma
{
public:
    virtual ~CArma() {}

    void Disparar(UWorld* World, const FVector& SpawnLocation, const FRotator& SpawnRotation)
    {
        if (!World) return;

        UClass* ClaseProyectil = ObtenerClaseProyectil();
        if (ClaseProyectil)
        {
            if (GEngine)
            {
                GEngine->AddOnScreenDebugMessage(1, 0.1f, FColor::Yellow, FString::Printf(TEXT("Factory Method → Disparando: %s"), *ClaseProyectil->GetName()));
            }

            FActorSpawnParameters SpawnParams;
            World->SpawnActor<AActor>(ClaseProyectil, SpawnLocation, SpawnRotation, SpawnParams);
        }
    }

protected:

    virtual UClass* ObtenerClaseProyectil() = 0;
};

class CArmaNormal : public CArma
{
protected:
    UClass* ObtenerClaseProyectil() override
    {
        return AProyectilNormal::StaticClass();
    }
};

class CArmaMisil : public CArma
{
protected:
    UClass* ObtenerClaseProyectil() override
    {
        return AProyectilMisil::StaticClass();
    }
};