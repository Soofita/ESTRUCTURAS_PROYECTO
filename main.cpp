#include "Juego.h"
#include <ctime>
#include <cstdlib>

int main()
{
    srand(time(nullptr));

    Juego juego;

    juego.menuPrincipal();

    return 0;
}
