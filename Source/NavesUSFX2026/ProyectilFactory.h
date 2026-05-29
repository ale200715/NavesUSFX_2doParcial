#pragma once
#include "CoreMinimal.h"

// 1. INTERFAZ DE PRODUCTO (Según Refactoring Guru)
class IProyectil {
public:
    // Destructor virtual para asegurar que la memoria se libere correctamente
    virtual ~IProyectil() {}

    // Método que todos los proyectiles deben implementar
    virtual void EjecutarComportamiento() = 0;
};

// 2. PRODUCTOS CONCRETOS

class ProyectilNormal : public IProyectil {
public:
    void EjecutarComportamiento() override {
        if (GEngine) {
            GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Cyan, TEXT("-> [Bala Estándar] Volando en línea recta a velocidad normal."));
        }
    }
};

class ProyectilLaser : public IProyectil {
public:
    void EjecutarComportamiento() override {
        if (GEngine) {
            GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("---> [Rayo Láser] Impacto instantáneo de alta energía."));
        }
    }
};
