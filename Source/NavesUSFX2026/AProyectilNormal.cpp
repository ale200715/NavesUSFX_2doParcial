// Fill out your copyright notice in the Description page of Project Settings.


#include "AProyectilNormal.h"
#include "GameFramework/ProjectileMovementComponent.h"

AProyectilNormal::AProyectilNormal()
{
    // Obtenemos el componente de movimiento de forma segura
    UProjectileMovementComponent* ProjMovement =
        FindComponentByClass<UProjectileMovementComponent>();

    if (ProjMovement)
    {
        ProjMovement->InitialSpeed = 3000.f;
        ProjMovement->MaxSpeed = 3000.f;
    }
}
