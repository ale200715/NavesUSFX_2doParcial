// Fill out your copyright notice in the Description page of Project Settings.


#include "AProyectilMisil.h"
#include "GameFramework/ProjectileMovementComponent.h"

AProyectilMisil::AProyectilMisil()
{
    UProjectileMovementComponent* ProjMovement =
        FindComponentByClass<UProjectileMovementComponent>();

    if (ProjMovement)
    {
        ProjMovement->InitialSpeed = 1200.f;
        ProjMovement->MaxSpeed = 1200.f;
    }
}

