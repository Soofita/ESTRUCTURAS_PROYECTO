#ifndef ESTADOPUZZLE_H
#define ESTADOPUZZLE_H

#include <vector>
#include <utility>

using namespace std;

class EstadoPuzzle
{
private:

    vector<vector<int>> tablero;

    vector<vector<int>> objetivo =
    {
        {1,2,3},
        {4,5,6},
        {7,8,0}
    };

public:

    EstadoPuzzle();

    void mostrar();

    pair<int,int> encontrarVacio();

    bool moverFicha(int numero);

    bool moverPorPosicion(
        int fila,
        int columna
    );

    bool esValido(
        int fila,
        int columna
    );

    void mezclar(
        int movimientos
    );

    bool esMeta();

    int obtenerFicha(
        int fila,
        int columna
    );

    vector<vector<int>> getTablero();

    void setTablero(
        vector<vector<int>> nuevoTablero
    );
};

#endif