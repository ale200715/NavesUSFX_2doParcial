// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Bloque.h"
#include "BloqueConcreto.generated.h"

/**
 * 
 */
UCLASS()
class NAVESUSFX2026_API ABloqueConcreto : public ABloque
{
	GENERATED_BODY()
	
public:
    ABloqueConcreto();
    virtual FString ObtenerTipoBloque() const override
    {
        return TEXT("Bloque de Concreto - Resistencia media");
    }
};
