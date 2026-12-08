#include "SolucionadorAStar.h"
#include "NodoAStar.h"

#include <iostream>
#include <queue>
#include <set>
#include <stack>
#include <cmath>

using namespace std;

// hace que la cola saque primero el nodo con menor f
struct Comparador
{
    bool operator()(
        NodoAStar* a,
        NodoAStar* b
        )
    {
        return a->f > b->f;
    }
};

int SolucionadorAStar::distanciaManhattan(
    vector<vector<int>> actual,
    vector<vector<int>> meta
)
{
    int distancia = 0;

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            int valor = actual[i][j];

            // el 0 es el hueco vacio, ese no lo contamos
            if (valor == 0)
                continue;

            // busca donde deberia ir este numero en la meta
            for (int x = 0; x < 3; x++)
            {
                for (int y = 0; y < 3; y++)
                {
                    if (meta[x][y] == valor)
                    {
                        distancia += abs(i - x)
                            + abs(j - y);
                    }
                }
            }
        }
    }

    return distancia;
}

void SolucionadorAStar::mostrarEstado(
    vector<vector<int>> estado
)
{
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            // pone guion bajo donde va el espacio vacio
            if (estado[i][j] == 0)
                cout << "_ ";
            else
                cout << estado[i][j] << " ";
        }

        cout << endl;
    }

    cout << endl;
}

vector<vector<vector<int>>> SolucionadorAStar::generarVecinos(
    vector<vector<int>> estado
)
{
    vector<vector<vector<int>>> vecinos;

    int filaVacia = 0;
    int colVacia = 0;

    // localiza donde esta el 0
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (estado[i][j] == 0)
            {
                filaVacia = i;
                colVacia = j;
            }
        }
    }

    // arriba, abajo, izquierda y derecha
    int dx[4] = { -1, 1, 0, 0 };
    int dy[4] = { 0, 0, -1, 1 };

    for (int k = 0; k < 4; k++)
    {
        int nuevaFila = filaVacia + dx[k];
        int nuevaCol = colVacia + dy[k];

        // revisa que no se salga del tablero de 3x3
        if (nuevaFila >= 0 &&
            nuevaFila < 3 &&
            nuevaCol >= 0 &&
            nuevaCol < 3)
        {
            vector<vector<int>> nuevoEstado =
                estado;

            // intercambia el hueco con la ficha de al lado
            swap(
                nuevoEstado[filaVacia][colVacia],
                nuevoEstado[nuevaFila][nuevaCol]
            );

            vecinos.push_back(
                nuevoEstado
            );
        }
    }

    return vecinos;
}

string SolucionadorAStar::serializar(
    vector<vector<int>> estado
)
{
    string resultado;

    // junta todos los numeros en una sola cadena
    for (auto fila : estado)
    {
        for (auto valor : fila)
        {
            resultado +=
                to_string(valor);
        }
    }

    return resultado;
}

void SolucionadorAStar::resolver(
    vector<vector<int>> inicio,
    vector<vector<int>> meta
)
{
    // nodos pendientes por revisar ordenados por mejor f
    priority_queue<
        NodoAStar*,
        vector<NodoAStar*>,
        Comparador
    > abiertos;

    // tableros que ya revisamos para no repetir trabajo
    set<string> cerrados;

    NodoAStar* raiz =
        new NodoAStar(
            inicio,
            0,
            distanciaManhattan(
                inicio,
                meta
            ),
            nullptr
        );

    abiertos.push(raiz);

    while (!abiertos.empty())
    {
        NodoAStar* actual =
            abiertos.top();

        abiertos.pop();

        // si ya llegamos, reconstruimos los pasos desde el final al inicio
        if (actual->estado == meta)
        {
            cout << "\n";
            cout << "================================\n";
            cout << "      SOLUCION ENCONTRADA\n";
            cout << "================================\n";

            // usamos una pila para voltear el orden y mostrar del inicio al final
            stack<vector<vector<int>>> camino;

            NodoAStar* temp = actual;

            while (temp != nullptr)
            {
                camino.push(
                    temp->estado
                );

                temp = temp->padre;
            }

            int paso = 1;

            while (!camino.empty())
            {
                cout << "\nPaso "
                    << paso++
                    << endl;

                mostrarEstado(
                    camino.top()
                );

                camino.pop();
            }

            cout << "Movimientos: "
                << paso - 2
                << endl;

            return;
        }

        string clave =
            serializar(
                actual->estado
            );

        if (cerrados.count(clave))
        {
            continue;
        }

        cerrados.insert(clave);

        auto vecinos =
            generarVecinos(
                actual->estado
            );

        for (auto vecino : vecinos)
        {
            string claveVecino =
                serializar(vecino);

            // ignora estados ya visitados
            if (cerrados.count(
                claveVecino))
            {
                continue;
            }

            int g =
                actual->g + 1;

            int h =
                distanciaManhattan(
                    vecino,
                    meta
                );

            NodoAStar* nuevo =
                new NodoAStar(
                    vecino,
                    g,
                    h,
                    actual
                );

            abiertos.push(
                nuevo
            );
        }
    }

    cout << "\nNo se encontro solucion.\n";
}