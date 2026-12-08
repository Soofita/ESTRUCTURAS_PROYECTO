#ifndef JUEGO_H
#define JUEGO_H

#include "EstadoPuzzle.h"
#include "SolucionadorAStar.h"
#include "GestorArchivos.h"
#include <string>

using namespace std;

// Clase principal del sistema.
// Se encarga de controlar los menús, las partidas,
// las puntuaciones y la interacción del usuario.
class Juego
{
private:

    // Objeto que representa el tablero actual.
    EstadoPuzzle puzzle;

    // Objeto encargado de guardar y mostrar puntajes.
    GestorArchivos gestor;

    // Contador de movimientos realizados durante una partida.
    int movimientos;

    // Puntaje acumulado del jugador.
    int puntuacion;

    // Nombre o alias del jugador.
    string nombreJugador;

public:

    // Constructor de la clase.
    Juego();

    // Muestra el menú principal de la aplicación.
    void menuPrincipal();

    // Ejecuta el modo de juego manual.
    void modoManual();

    // Ejecuta el modo inteligente utilizando A*.
    void modoInteligente();
};

#endif