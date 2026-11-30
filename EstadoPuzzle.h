#ifndef ESTADOPUZZLE_H
#define ESTADOPUZZLE_H

#include <vector>
#include <utility>

using namespace std;

class EstadoPuzzle
{
private:

    vector<vector<int>> tablero;

public:

    EstadoPuzzle();

    void mostrar();

    pair<int,int> encontrarVacio();

    bool moverFicha(int numero);

    bool esValido(int fila, int columna);
};

#endif