#include "Juego.h"
#include <iostream>

using namespace std;

Juego::Juego()
{
    movimientos = 0;
}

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
        cout << "2. Salir\n";
        cout << "Seleccione: ";

        cin >> opcion;

        switch(opcion)
        {
            case 1:
                modoManual();
                break;

            case 2:
                cout << "\nHasta luego.\n";
                break;

            default:
                cout << "\nOpcion invalida.\n";
        }

    }while(opcion != 2);
}

void Juego::modoManual()
{
    int opcion;

    do
    {
        cout << "\n";
        cout << "=====================\n";
        cout << "    MODO MANUAL\n";
        cout << "=====================\n";

        cout << "Movimientos: "
             << movimientos
             << "\n";

        puzzle.mostrar();

        cout << "1. Nuevo juego facil\n";
        cout << "2. Nuevo juego dificil\n";
        cout << "3. Mover ficha\n";
        cout << "4. Regresar\n";
        cout << "Seleccione: ";

        cin >> opcion;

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

                cout << "Ingrese la ficha a mover: ";
                cin >> ficha;

                if(puzzle.moverFicha(ficha))
                {
                    movimientos++;

                    if(puzzle.esMeta())
                    {
                        puzzle.mostrar();

                        cout << "\n";
                        cout << "************************\n";
                        cout << "     FELICIDADES\n";
                        cout << "************************\n";
                        cout << "Has resuelto el puzzle.\n";
                        cout << "Movimientos realizados: "
                             << movimientos
                             << endl;
                    }
                }
                else
                {
                    cout << "\nMovimiento invalido.\n";
                }

                break;
            }

            case 4:
                break;

            default:
                cout << "\nOpcion invalida.\n";
        }

    }while(opcion != 4);
}