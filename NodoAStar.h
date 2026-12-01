#ifndef NODOASTAR_H
#define NODOASTAR_H

#include <vector>

using namespace std;

class NodoAStar
{
public:

    vector<vector<int>> estado;

    int g; // costo acumulado
    int h; // heurística
    int f; // g + h

    NodoAStar* padre;

    NodoAStar(
        vector<vector<int>> estado,
        int g,
        int h,
        NodoAStar* padre
    );
};

#endif