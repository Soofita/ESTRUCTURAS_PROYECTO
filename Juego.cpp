#include "Juego.h"
#include <iostream>
#include <limits>

using namespace std;

// Constructor de la clase Juego.
// Inicializa los contadores y deja vacío el nombre del jugador.
Juego::Juego()
{
    movimientos = 0;
    puntuacion = 0;
    nombreJugador = "";
}

// Muestra el menú principal de la aplicación y permite
// acceder a los distintos modos disponibles.
void Juego::menuPrincipal()
{
    int opcion;

    do
    {
        cout << "\n";
        cout << "=====================\n";
        cout << "      8 PUZZLE\n";
        cout << "=====================\n";
        cout << "1. Modo Manual\n";
        cout << "2. Modo Inteligente\n";
        cout << "3. Ranking\n";
        cout << "4. Salir\n";
        cout << "Seleccione: ";

        // Valida que el usuario introduzca un dato numérico.
        if(!(cin >> opcion))
        {
            cin.clear();
            cin.ignore(1000,'\n');

            cout << "Entrada invalida\n";
            continue;
        }

        switch(opcion)
        {
            case 1:
                // Accede al modo de juego manual.
                modoManual();
                break;

            case 2:
                // Ejecuta el solucionador automático.
                modoInteligente();
                break;

            case 3:
                // Muestra la tabla de puntuaciones.
                gestor.mostrarRanking();
                break;

            case 4:
                cout << "Hasta luego\n";
                break;

            default:
                cout << "Opcion invalida\n";
        }

    }
    while(opcion != 4);
}

// Permite al usuario jugar manualmente el puzzle.
void Juego::modoManual()
{
    // Solicita el nombre únicamente la primera vez.
    if(nombreJugador.empty())
    {
        cin.ignore();

        cout << "Ingrese su nombre: ";
        getline(cin, nombreJugador);
    }

    int opcion;

    do
    {
        cout << "\n";
        cout << "========================\n";
        cout << "      MODO MANUAL\n";
        cout << "========================\n";

        cout << "Jugador: "
             << nombreJugador
             << endl;

        cout << "Puntuacion: "
             << puntuacion
             << endl;

        cout << "Movimientos: "
             << movimientos
             << endl;

        // Muestra el estado actual del tablero.
        puzzle.mostrar();

        cout << "1. Nuevo juego facil\n";
        cout << "2. Nuevo juego dificil\n";
        cout << "3. Mover ficha\n";
        cout << "4. Ver tablero\n";
        cout << "5. Regresar\n";

        cout << "Seleccione: ";

        // Validación de entrada.
        if(!(cin >> opcion))
        {
            cin.clear();
            cin.ignore(1000,'\n');

            cout << "Entrada invalida\n";
            continue;
        }

        switch(opcion)
        {
            // Genera una nueva partida de baja dificultad.
            case 1:
            {
                puzzle = EstadoPuzzle();
                puzzle.mezclar(15);

                movimientos = 0;

                break;
            }

            // Genera una nueva partida de mayor dificultad.
            case 2:
            {
                puzzle = EstadoPuzzle();
                puzzle.mezclar(60);

                movimientos = 0;

                break;
            }

            // Permite mover una ficha seleccionada por el usuario.
            case 3:
            {
                int ficha;

                cout << "Ficha a mover: ";

                if(!(cin >> ficha))
                {
                    cin.clear();
                    cin.ignore(1000,'\n');

                    cout << "Entrada invalida\n";
                    break;
                }

                // Intenta realizar el movimiento.
                if(puzzle.moverFicha(ficha))
                {
                    movimientos++;

                    // Comprueba si el jugador resolvió el puzzle.
                    if(puzzle.esMeta())
                    {
                        int puntos = 100 - movimientos;

                        // Evita que el puntaje sea negativo.
                        if(puntos < 0)
                        {
                            puntos = 0;
                        }

                        puntuacion += puntos;

                        // Guarda el resultado en el archivo
                        // de puntuaciones.
                        gestor.guardarPuntaje(
                            nombreJugador,
                            puntos
                        );

                        puzzle.mostrar();

                        cout << "\n";
                        cout << "************************\n";
                        cout << "     FELICIDADES\n";
                        cout << "************************\n";

                        cout << "Jugador: "
                             << nombreJugador
                             << endl;

                        cout << "Movimientos: "
                             << movimientos
                             << endl;

                        cout << "Puntos obtenidos: "
                             << puntos
                             << endl;

                        cout << "Puntuacion total: "
                             << puntuacion
                             << endl;
                    }
                }
                else
                {
                    cout << "Movimiento invalido\n";
                }

                break;
            }

            // Muestra nuevamente el tablero actual.
            case 4:
            {
                puzzle.mostrar();
                break;
            }

            case 5:
                break;

            default:
                cout << "Opcion invalida\n";
        }

    }
    while(opcion != 5);
}

// Ejecuta el algoritmo A* para resolver
// automáticamente el estado actual del puzzle.
void Juego::modoInteligente()
{
    SolucionadorAStar solver;

    // Estado objetivo del rompecabezas.
    vector<vector<int>> meta =
    {
        {1,2,3},
        {4,5,6},
        {7,8,0}
    };

    // Obtiene el estado actual del tablero.
    vector<vector<int>> inicio =
        puzzle.getTablero();

    cout << "\n";
    cout << "=========================\n";
    cout << "   MODO INTELIGENTE\n";
    cout << "=========================\n";

    // Ejecuta el algoritmo A* para encontrar
    // la mejor solución al problema.
    solver.resolver(
        inicio,
        meta
    );
}