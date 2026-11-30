#include "EstadoPuzzle.h"
#include <iostream>
#include <cmath>
using namespace std;


// Constructor
EstadoPuzzle::EstadoPuzzle()
{
    tablero =
    {
        {1,2,3},
        {4,5,6},
        {7,8,0}
    };
}

EstadoPuzzle puzzle;

//mostrar tablero
void EstadoPuzzle::mostrar()
{
    cout << "\n";

    for(int i=0;i<3;i++)
    {
        for(int j=0;j<3;j++)
        {
            if(tablero[i][j] == 0)
                cout << "_ ";
            else
                cout << tablero[i][j] << " ";
        }

        cout << endl;
    }

    cout << endl;
}

//encontrar espacio vacío
pair<int,int> EstadoPuzzle::encontrarVacio()
{
    for(int i=0;i<3;i++)
    {
        for(int j=0;j<3;j++)
        {
            if(tablero[i][j] == 0)
            {
                return {i,j};
            }
        }
    }

    return {-1,-1};
}

//validar posicion
bool EstadoPuzzle::esValido(int fila, int columna)
{
    return fila >= 0 &&
           fila < 3 &&
           columna >= 0 &&
           columna < 3;
}

//mover ficha
bool EstadoPuzzle::moverFicha(int numero)
{
    pair<int,int> vacio = encontrarVacio();

    int filaVacia = vacio.first;
    int columnaVacia = vacio.second;

    for(int i=0;i<3;i++)
    {
        for(int j=0;j<3;j++)
        {
            if(tablero[i][j] == numero)
            {
                int distancia =
                    abs(i - filaVacia) +
                    abs(j - columnaVacia);

                if(distancia == 1)
                {
                    swap(
                        tablero[i][j],
                        tablero[filaVacia][columnaVacia]
                    );

                    return true;
                }
            }
        }
    }

    return false;
}