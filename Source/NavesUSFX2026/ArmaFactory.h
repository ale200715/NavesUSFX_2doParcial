#pragma once
#include "CoreMinimal.h"
#include "AProyectilNormal.h"  // ← includes de los productos reales
#include "AProyectilMisil.h"
#include "Engine/Engine.h" 

// ============================================================
// CREADOR ABSTRACTO — define el Factory Method
// ============================================================
class CArma
{
public:
    virtual ~CArma() {}

    // Operación principal: usa el factory method internamente
    void Disparar(UWorld* World,
        const FVector& SpawnLocation,
        const FRotator& SpawnRotation)
    {
        if (!World) return;

        UClass* ClaseProyectil = ObtenerClaseProyectil();
        if (ClaseProyectil)
        {
            // ← Mensaje que demuestra el patrón en pantalla
            if (GEngine)
            {
                GEngine->AddOnScreenDebugMessage(1, 0.1f, FColor::Yellow,
                    FString::Printf(TEXT("Factory Method → Disparando: %s"),
                        *ClaseProyectil->GetName()));
            }

            FActorSpawnParameters SpawnParams;
            World->SpawnActor<AActor>(ClaseProyectil, SpawnLocation,
                SpawnRotation, SpawnParams);
        }
    }

protected:
    // EL FACTORY METHOD — subclases lo sobreescriben
    virtual UClass* ObtenerClaseProyectil() = 0;
};

// ============================================================
// CREADORES CONCRETOS
// ============================================================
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