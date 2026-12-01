#ifndef JUEGO_H
#define JUEGO_H

#include "EstadoPuzzle.h"

class Juego
{
private:
    EstadoPuzzle puzzle;
    int movimientos;

public:
    Juego();
    void menuPrincipal();
    void modoManual();
};

#endif