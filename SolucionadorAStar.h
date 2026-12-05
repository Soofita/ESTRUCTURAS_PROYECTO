#ifndef SOLUCIONADORASTAR_H
#define SOLUCIONADORASTAR_H

#include <vector>
#include <string>

using namespace std;

class SolucionadorAStar
{
public:

    int distanciaManhattan(
        vector<vector<int>> actual,
        vector<vector<int>> meta
    );

    void mostrarEstado(
        vector<vector<int>> estado
    );

    vector<vector<vector<int>>> generarVecinos(
        vector<vector<int>> estado
    );

    string serializar(
        vector<vector<int>> estado
    );

    void resolver(
        vector<vector<int>> inicio,
        vector<vector<int>> meta
    );
};

#endif