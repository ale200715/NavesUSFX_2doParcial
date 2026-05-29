// Fill out your copyright notice in the Description page of Project Settings.

#include "BloqueMadera.h"
#include "UObject/ConstructorHelpers.h"

ABloqueMadera::ABloqueMadera()
{
    static ConstructorHelpers::FObjectFinder<UMaterial> Mat(
        TEXT("/Game/StarterContent/Materials/M_Wood_Oak.M_Wood_Oak"));
    if (Mat.Succeeded())
    {
        MeshBloque->SetMaterial(0, Mat.Object);
    }
}