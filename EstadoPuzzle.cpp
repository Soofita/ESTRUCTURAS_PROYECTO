#include "EstadoPuzzle.h"

#include <iostream>
#include <cmath>
#include <cstdlib>
#include <algorithm>

using namespace std;

EstadoPuzzle::EstadoPuzzle()
{
    tablero =
    {
        {1,2,3},
        {4,5,6},
        {7,8,0}
    };
}

void EstadoPuzzle::mostrar()
{
    cout << "\n";

    for(int i = 0; i < 3; i++)
    {
        for(int j = 0; j < 3; j++)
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

pair<int,int> EstadoPuzzle::encontrarVacio()
{
    for(int i = 0; i < 3; i++)
    {
        for(int j = 0; j < 3; j++)
        {
            if(tablero[i][j] == 0)
            {
                return {i,j};
            }
        }
    }

    return {-1,-1};
}

bool EstadoPuzzle::esValido(
    int fila,
    int columna
)
{
    return fila >= 0 &&
           fila < 3 &&
           columna >= 0 &&
           columna < 3;
}

bool EstadoPuzzle::moverFicha(
    int numero
)
{
    pair<int,int> vacio =
        encontrarVacio();

    int filaVacia =
        vacio.first;

    int columnaVacia =
        vacio.second;

    for(int i = 0; i < 3; i++)
    {
        for(int j = 0; j < 3; j++)
        {
            if(tablero[i][j] == numero)
            {
                int distancia =
                    abs(i - filaVacia)
                    +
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

bool EstadoPuzzle::moverPorPosicion(
    int fila,
    int columna
)
{
    if(
        fila < 0 ||
        fila > 2 ||
        columna < 0 ||
        columna > 2
    )
    {
        return false;
    }

    return moverFicha(
        tablero[fila][columna]
    );
}

int EstadoPuzzle::obtenerFicha(
    int fila,
    int columna
)
{
    return tablero[fila][columna];
}

void EstadoPuzzle::mezclar(
    int movimientos
)
{
    for(int k = 0; k < movimientos; k++)
    {
        pair<int,int> vacio =
            encontrarVacio();

        int fila =
            vacio.first;

        int columna =
            vacio.second;

        vector<int> opciones;

        if(esValido(
            fila - 1,
            columna))
        {
            opciones.push_back(
                tablero[fila - 1][columna]
            );
        }

        if(esValido(
            fila + 1,
            columna))
        {
            opciones.push_back(
                tablero[fila + 1][columna]
            );
        }

        if(esValido(
            fila,
            columna - 1))
        {
            opciones.push_back(
                tablero[fila][columna - 1]
            );
        }

        if(esValido(
            fila,
            columna + 1))
        {
            opciones.push_back(
                tablero[fila][columna + 1]
            );
        }

        int indice =
            rand() % opciones.size();

        moverFicha(
            opciones[indice]
        );
    }
}

bool EstadoPuzzle::esMeta()
{
    return tablero == objetivo;
}

vector<vector<int>> EstadoPuzzle::getTablero()
{
    return tablero;
}

void EstadoPuzzle::setTablero(
    vector<vector<int>> nuevoTablero
)
{
    tablero = nuevoTablero;
}