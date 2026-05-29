// Fill out your copyright notice in the Description page of Project Settings.


#include "BloqueConcreto.h"
#include "UObject/ConstructorHelpers.h"

ABloqueConcreto::ABloqueConcreto()
{
    static ConstructorHelpers::FObjectFinder<UMaterial> Mat(
        TEXT("/Game/StarterContent/Materials/M_Concrete_Tiles.M_Concrete_Tiles"));
    if (Mat.Succeeded())
    {
        MeshBloque->SetMaterial(0, Mat.Object);
    }
}

