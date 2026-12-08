#include "EstadoPuzzle.h"

#include <iostream>
#include <cmath>
#include <cstdlib>
#include <algorithm>

using namespace std;

// Constructor de la clase.
// Inicializa el tablero en el estado objetivo.
EstadoPuzzle::EstadoPuzzle()
{
    tablero =
    {
        {1,2,3},
        {4,5,6},
        {7,8,0}
    };
}

// Muestra el tablero actual en consola.
// El valor 0 se representa mediante un guion bajo.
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

// Busca la posición de la casilla vacía (0)
// y devuelve su fila y columna.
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

// Verifica si una posición pertenece al tablero.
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

// Mueve una ficha si se encuentra junto al espacio vacío.
// Devuelve true si el movimiento fue realizado correctamente.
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
                // Se calcula la distancia Manhattan entre la ficha
                // seleccionada y el espacio vacío.
                int distancia =
                    abs(i - filaVacia)
                    +
                    abs(j - columnaVacia);

                // Solo se permite mover fichas adyacentes.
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

// Permite mover una ficha indicando directamente
// la posición donde se hizo clic en la interfaz.
bool EstadoPuzzle::moverPorPosicion(
    int fila,
    int columna
)
{
    // Verifica que la posición esté dentro de los límites.
    if(
        fila < 0 ||
        fila > 2 ||
        columna < 0 ||
        columna > 2
    )
    {
        return false;
    }

    // Obtiene el valor de la ficha y usa la lógica
    // normal de movimiento.
    return moverFicha(
        tablero[fila][columna]
    );
}

// Devuelve el valor almacenado en una casilla específica.
int EstadoPuzzle::obtenerFicha(
    int fila,
    int columna
)
{
    return tablero[fila][columna];
}

// Mezcla el tablero realizando una cantidad determinada
// de movimientos válidos aleatorios.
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

        // Se agregan las fichas vecinas que pueden moverse
        // hacia el espacio vacío.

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

        // Se elige una ficha vecina al azar.
        int indice =
            rand() % opciones.size();

        moverFicha(
            opciones[indice]
        );
    }
}

// Comprueba si el tablero actual coincide
// con el estado objetivo.
bool EstadoPuzzle::esMeta()
{
    return tablero == objetivo;
}

// Devuelve una copia del tablero actual.
vector<vector<int>> EstadoPuzzle::getTablero()
{
    return tablero;
}

// Permite reemplazar completamente el tablero actual.
void EstadoPuzzle::setTablero(
    vector<vector<int>> nuevoTablero
)
{
    tablero = nuevoTablero;
}
