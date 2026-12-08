#ifndef GESTORARCHIVOS_H
#define GESTORARCHIVOS_H

#include <string>

using namespace std;

// Clase encargada de administrar los archivos del proyecto.
// Se utiliza para guardar puntajes y mostrar el ranking
// de los jugadores registrados.
class GestorArchivos
{
public:

    // Guarda en el archivo el nombre del jugador
    // junto con la puntuación obtenida.
    void guardarPuntaje(
        string nombre,
        int puntos
    );

    // Lee los puntajes almacenados y muestra
    // el ranking ordenado de mayor a menor.
    void mostrarRanking();
};

#endif