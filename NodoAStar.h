#ifndef NODOASTAR_H
#define NODOASTAR_H

#include <vector>

using namespace std;

// guarda un tablero y que tan bueno es el camino hasta aqui
class NodoAStar
{
public:

    vector<vector<int>> estado;

    int g; // costo desde el inicio

    int h; // heurística Manhattan

    int f; // f = g + h

    NodoAStar* padre;

    NodoAStar(
        vector<vector<int>> estado,
        int g,
        int h,
        NodoAStar* padre
    );
};

#endif