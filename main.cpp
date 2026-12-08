#include "Juego.h"
#include <ctime>
#include <cstdlib>

// Función principal del programa.
// Desde aquí inicia la ejecución de la aplicación.
int main()
{
    // Inicializa la semilla para generar números aleatorios
    // diferentes en cada ejecución.
    srand(time(nullptr));

    // Crea el objeto principal del juego.
    Juego juego;

    // Muestra el menú principal y controla
    // toda la interacción con el usuario.
    juego.menuPrincipal();

    return 0;
}