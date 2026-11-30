#include "Juego.h"
#include <iostream>

using namespace std;

//menu principal
void Juego::menuPrincipal()
{
    int opcion;

    do
    {
        cout << "\n";
        cout << "===== 8 PUZZLE =====\n";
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
                cout << "Hasta luego\n";
                break;

            default:
                cout << "Opcion invalida\n";
        }

    }while(opcion != 2);
}

//modo manual
void Juego::modoManual()
{
    int ficha;

    while(true)
    {
        puzzle.mostrar();

        cout << "Mover ficha (0 para salir): ";
        cin >> ficha;

        if(ficha == 0)
        {
            break;
        }

        if(!puzzle.moverFicha(ficha))
        {
            cout << "Movimiento invalido\n";
        }
    }
}

