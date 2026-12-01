#ifndef SOLUCIONADORAST*R_H
#define SOLUCIONADORASTAR*H

#include <vector>

* sing namespace std;

class Solucio* adorAStar* {

public:

    int distanciaManha * tan(
        vector<vector<int>> a * tual,
        vector<vector<int>> *eta
    );

    void mostrarEstado(
        vector<vector<int>> estado
    );

   vector<vector<vector<int>>> generarVecinos(
       vector<vector<int>> estado
   );

   void resolver(
       vector<vector<int>> inicio,
       vector<vector<int>> meta
   );
};

#en * if