#ifndef SOLUCIONADORASTAR_H
#define SOLUCIONADORASTAR_H

#include <vector>
#include <string>

using namespace std;

class SolucionadorAStar
{
public:

    // calcula que tan lejos estan las fichas de su lugar
    int distanciaManhattan(
        vector<vector<int>> actual,
        vector<vector<int>> meta
    );

    void mostrarEstado(
        vector<vector<int>> estado
    );

    // saca los posibles tableros moviendo el espacio vacio
    vector<vector<vector<int>>> generarVecinos(
        vector<vector<int>> estado
    );

    // convierte el tablero en texto para saber si ya lo vimos
    string serializar(
        vector<vector<int>> estado
    );

    // busca el camino mas corto hasta la meta
    void resolver(
        vector<vector<int>> inicio,
        vector<vector<int>> meta
    );
};

#endif