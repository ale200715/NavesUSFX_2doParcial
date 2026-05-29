// Fill out your copyright notice in the Description page of Project Settings.


#include "BloqueMetalico.h"
#include "UObject/ConstructorHelpers.h"

ABloqueMetalico::ABloqueMetalico()
{
    static ConstructorHelpers::FObjectFinder<UMaterial> Mat(
        TEXT("/Game/StarterContent/Materials/M_Metal_Steel.M_Metal_Steel"));
    if (Mat.Succeeded())
    {
        MeshBloque->SetMaterial(0, Mat.Object);
    }
}
