#include "GestorArchivos.h"
#include <fstream>
#include <iostream>
#include <vector>
#include <algorithm>
#include <sstream>

using namespace std;

void GestorArchivos::guardarPuntaje(
    string nombre,
    int puntos
)
{
    ofstream archivo(
        "puntajes.txt",
        ios::app
    );

    archivo
        << nombre
        << ","
        << puntos
        << endl;

    archivo.close();
}

void GestorArchivos::mostrarRanking()
{
    ifstream archivo("puntajes.txt");

    if(!archivo)
    {
        cout << "\nNo hay puntajes registrados.\n";
        return;
    }

    vector<pair<string,int>> ranking;

    string linea;

    while(getline(archivo,linea))
    {
        stringstream ss(linea);

        string nombre;
        string puntosTexto;

        getline(ss,nombre,',');
        getline(ss,puntosTexto);

        ranking.push_back(
            {
                nombre,
                stoi(puntosTexto)
            }
        );
    }

    archivo.close();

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

    for(size_t i=0;
        i<ranking.size();
        i++)
    {
        cout
            << i+1
            << ". "
            << ranking[i].first
            << " - "
            << ranking[i].second
            << " puntos"
            << endl;
    }

    cout << endl;
}