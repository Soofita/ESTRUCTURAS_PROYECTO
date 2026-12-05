#ifndef JUEGO_H
#define JUEGO_H

#include "EstadoPuzzle.h"
#include "SolucionadorAStar.h"
#include "GestorArchivos.h"
#include <string>

using namespace std;

class Juego
{
private:

    EstadoPuzzle puzzle;

    GestorArchivos gestor;

    int movimientos;

    int puntuacion;

    string nombreJugador;

public:

    Juego();

    void menuPrincipal();

    void modoManual();

    void modoInteligente();
};

#endif