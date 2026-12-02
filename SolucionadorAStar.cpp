#include "../include/SolucionadorAStar.h"
#include <iostream>
#include <cmath>
#include <algorithm>

using namespace std;

int SolucionadorAStar::distanciaManhattan(
    vector<vector<int>> actual,
    vector<vector<int>> meta)
{
    int distancia = 0;

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            int valor = actual[i][j];

            if (valor == 0)
                continue;

            for (int x = 0; x < 3; x++)
            {
                for (int y = 0; y < 3; y++)
                {
                    if (meta[x][y] == valor)
                    {
                        distancia += abs(i - x)
                            + abs(j - y);
                    }
                }
            }
        }
    }

    return distancia;
}

void SolucionadorAStar::mostrarEstado(
    vector<vector<int>> estado)
{
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            cout << estado[i][j] << " ";
        }

        cout << endl;
    }

    cout << endl;
}

vector<vector<vector<int>>> SolucionadorAStar::generarVecinos(
    vector<vector<int>> estado)
{
    vector<vector<vector<int>>> vecinos;

    int filaVacia;
    int colVacia;

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (estado[i][j] == 0)
            {
                filaVacia = i;
                colVacia = j;
            }
        }
    }

    int dx[4] = { -1, 1, 0, 0 };
    int dy[4] = { 0, 0, -1, 1 };

    for (int k = 0; k < 4; k++)
    {
        int nuevaFila = filaVacia + dx[k];
        int nuevaCol = colVacia + dy[k];

        if (nuevaFila >= 0 &&
            nuevaFila < 3 &&
            nuevaCol >= 0 &&
            nuevaCol < 3)
        {
            vector<vector<int>> nuevoEstado =
                estado;

            swap(
                nuevoEstado[filaVacia][colVacia],
                nuevoEstado[nuevaFila][nuevaCol]
            );

            vecinos.push_back(nuevoEstado);
        }
    }

    return vecinos;
}

void SolucionadorAStar::resolver(
    vector<vector<int>> inicio,
    vector<vector<int>> meta)
{
    cout << "Estado inicial:\n";
    mostrarEstado(inicio);

    cout << "Heuristica Inicial = "
        << distanciaManhattan(inicio, meta)
        << endl;

    vector<vector<vector<int>>> vecinos =
        generarVecinos(inicio);

    cout << "\nVecinos generados:\n";

    for (int i = 0; i < vecinos.size(); i++)
    {
        cout << "\nVecino "
            << i + 1
            << endl;

        mostrarEstado(vecinos[i]);

        cout << "Manhattan = "
            << distanciaManhattan(
                vecinos[i],
                meta
            )
            << endl;
    }
}