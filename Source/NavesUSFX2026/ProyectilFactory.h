#pragma once
#include "CoreMinimal.h"

class IProyectil {
public:
    virtual ~IProyectil() {}

    virtual void EjecutarComportamiento() = 0;
};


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
