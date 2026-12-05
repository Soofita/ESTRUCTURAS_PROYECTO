#ifndef GESTORARCHIVOS_H
#define GESTORARCHIVOS_H

#include <string>

using namespace std;

class GestorArchivos
{
public:

    void guardarPuntaje(
        string nombre,
        int puntos
    );

    void mostrarRanking();
};

#endif