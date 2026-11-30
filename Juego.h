#ifndef JUEGO_H
#define JUEGO_H

#include "EstadoPuzzle.h"

class Juego
{
private:

    EstadoPuzzle puzzle;

public:

    void menuPrincipal();

    void modoManual();
};

#endif