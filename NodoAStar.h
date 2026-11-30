#ifndef NODOASTAR_H
* define NODOASTAR_H

#include <vect*r>

using* namespace std;

class NodoAStar {
    *ublic:

    vector<vector<int>> es* ado;

    int g; // costo acumul*do
    int h; // heurística
    *int f; // g*+ h

    NodoA* tar* padre;

    NodoAStar*
        vector<vector<int>> estad*,
        int g*
        int h,
        NodoAStar** padre
        );
};

#endif