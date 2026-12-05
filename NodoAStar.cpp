#include "NodoAStar.h"
#include <vector>

using namespace std;

NodoAStar::NodoAStar(
    vector<vector<int>> estado,
    int g,
    int h,
    NodoAStar* padre
)
{
    this->estado = estado;

    this->g = g;
    this->h = h;

    this->f = g + h;

    this->padre = padre;
}