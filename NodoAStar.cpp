#include "NodoAStar.h"

// acomoda los datos iniciales del nodo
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
    // suma g y h para tener la puntuacion total
    this->f = g + h;
    this->padre = padre;
}