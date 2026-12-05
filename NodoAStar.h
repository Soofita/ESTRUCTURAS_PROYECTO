#ifndef NODOASTAR_H
#define NODOASTAR_H

#include <vector>

using namespace std;

class NodoAStar
{
public:
    vector<vector<int>> estado;
    int g;
    int h;
    int f;
    NodoAStar* padre;

    NodoAStar(
        vector<vector<int>> estado,
        int g,
        int h,
        NodoAStar* padre
    );
};

#endif