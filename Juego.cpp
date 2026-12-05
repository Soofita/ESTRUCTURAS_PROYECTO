#include "Juego.h"
#include <iostream>
#include <limits>

using namespace std;

Juego::Juego()
{
    movimientos = 0;
    puntuacion = 0;
    nombreJugador = "";
}

void Juego::menuPrincipal()
{
    int opcion;

    do
    {
        cout << "\n";
        cout << "=====================\n";
        cout << "       8 PUZZLE\n";
        cout << "=====================\n";
        cout << "1. Modo Manual\n";
        cout << "2. Modo Inteligente\n";
        cout << "3. Ranking\n";
        cout << "4. Salir\n";
        cout << "Seleccione: ";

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
                modoManual();
                break;

            case 2:
                modoInteligente();
                break;

            case 3:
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

void Juego::modoManual()
{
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

        puzzle.mostrar();

        cout << "1. Nuevo juego facil\n";
        cout << "2. Nuevo juego dificil\n";
        cout << "3. Mover ficha\n";
        cout << "4. Ver tablero\n";
        cout << "5. Regresar\n";

        cout << "Seleccione: ";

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
            {
                puzzle = EstadoPuzzle();
                puzzle.mezclar(15);
                movimientos = 0;
                break;
            }

            case 2:
            {
                puzzle = EstadoPuzzle();
                puzzle.mezclar(60);
                movimientos = 0;
                break;
            }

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

                if(puzzle.moverFicha(ficha))
                {
                    movimientos++;

                    if(puzzle.esMeta())
                    {
                        int puntos = 100 - movimientos;

                        if(puntos < 0)
                        {
                            puntos = 0;
                        }

                        puntuacion += puntos;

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

void Juego::modoInteligente()
{
    SolucionadorAStar solver;

    vector<vector<int>> meta =
    {
        {1,2,3},
        {4,5,6},
        {7,8,0}
    };

    vector<vector<int>> inicio =
        puzzle.getTablero();

    cout << "\n";
    cout << "=========================\n";
    cout << "   MODO INTELIGENTE\n";
    cout << "=========================\n";

    solver.resolver(
        inicio,
        meta
    );
}