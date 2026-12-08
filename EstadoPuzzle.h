#ifndef ESTADOPUZZLE_H
#define ESTADOPUZZLE_H

#include <vector>
#include <utility>

using namespace std;

// Clase encargada de representar el tablero del 8 Puzzle
// y todas las operaciones relacionadas con él.
class EstadoPuzzle
{
private:

    // Matriz que almacena el estado actual del tablero.
    vector<vector<int>> tablero;

    // Estado objetivo que se debe alcanzar para ganar.
    vector<vector<int>> objetivo =
    {
        {1,2,3},
        {4,5,6},
        {7,8,0}
    };

public:

    // Constructor que inicializa el tablero.
    EstadoPuzzle();

    // Muestra el tablero actual en consola.
    void mostrar();

    // Busca la ubicación de la casilla vacía.
    pair<int,int> encontrarVacio();

    // Intenta mover una ficha específica.
    bool moverFicha(int numero);

    // Mueve una ficha utilizando su posición
    // dentro de la matriz.
    bool moverPorPosicion(
        int fila,
        int columna
    );

    // Verifica si una posición pertenece al tablero.
    bool esValido(
        int fila,
        int columna
    );

    // Mezcla el tablero realizando movimientos aleatorios.
    void mezclar(
        int movimientos
    );

    // Comprueba si se alcanzó el estado meta.
    bool esMeta();

    // Devuelve el valor almacenado en una posición.
    int obtenerFicha(
        int fila,
        int columna
    );

    // Obtiene una copia completa del tablero actual.
    vector<vector<int>> getTablero();

    // Permite reemplazar el tablero por otro estado.
    void setTablero(
        vector<vector<int>> nuevoTablero
    );
};

#endif