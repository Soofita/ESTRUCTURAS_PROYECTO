#include "GestorArchivos.h"
#include <fstream>
#include <iostream>
#include <vector>
#include <algorithm>
#include <sstream>

using namespace std;

// Guarda el nombre del jugador y su puntaje
// dentro del archivo puntajes.txt.
void GestorArchivos::guardarPuntaje(
    string nombre,
    int puntos
)
{
    // Abre el archivo en modo agregar para no borrar
    // los puntajes registrados anteriormente.
    ofstream archivo(
        "puntajes.txt",
        ios::app
    );

    // Guarda la información con el formato:
    // Nombre,Puntos
    archivo
        << nombre
        << ","
        << puntos
        << endl;

    archivo.close();
}

// Muestra el ranking de los jugadores ordenado
// de mayor a menor puntuación.
void GestorArchivos::mostrarRanking()
{
    ifstream archivo("puntajes.txt");

    // Si el archivo no existe o no se puede abrir,
    // se informa al usuario.
    if(!archivo)
    {
        cout << "\nNo hay puntajes registrados.\n";
        return;
    }

    // Vector donde se almacenarán todos los registros.
    vector<pair<string,int>> ranking;

    string linea;

    // Lee cada línea del archivo.
    while(getline(archivo,linea))
    {
        stringstream ss(linea);

        string nombre;
        string puntosTexto;

        // Separa el nombre y los puntos usando
        // la coma como delimitador.
        getline(ss,nombre,',');
        getline(ss,puntosTexto);

        ranking.push_back(
        {
            nombre,
            stoi(puntosTexto)
        });
    }

    archivo.close();

    // Ordena los registros de mayor a menor puntaje.
    sort(
        ranking.begin(),
        ranking.end(),
        [](const pair<string,int>& a,
           const pair<string,int>& b)
        {
            return a.second > b.second;
        }
    );

    cout << "\n";
    cout << "====================\n";
    cout << "      RANKING\n";
    cout << "====================\n";

    // Muestra la posición, el nombre y la puntuación
    // de cada jugador.
    for(size_t i = 0;
        i < ranking.size();
        i++)
    {
        cout
            << i + 1
            << ". "
            << ranking[i].first
            << " - "
            << ranking[i].second
            << " puntos"
            << endl;
    }

    cout << endl;
}