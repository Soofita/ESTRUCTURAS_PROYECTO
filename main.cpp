#include "Juego.h"
#include <iostream>
#include <ctime>
using namespace std;

int main()
{
    srand(time(nullptr));
    Juego juego;
    juego.menuPrincipal();

    return 0;
}