// common.h
// Includes, constantes y tipos compartidos por todos los módulos.
// Aquí se declara "using namespace std;" una sola vez: todos los módulos
// incluyen este archivo, por lo que ninguno necesita escribir "std::".

#ifndef COMMON_H
#define COMMON_H

#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>
#include <random>
#include <algorithm>

using namespace std;

const int TAM_PUNTERO = 4;   // bytes que ocupa un puntero / dirección de bloque
const int LIBRE = -1;        // dueño de un bloque libre
const int FIN_CADENA = -1;   // puntero nulo (fin de una cadena de bloques)

enum Mecanismo { CONTIGUA = 1, ENLAZADA = 2, INDEXADA = 3 };

enum ResultadoAsignacion { ASIGNADO, SIN_ESPACIO, FRAGMENTACION_EXTERNA };

// Resultado de simular el acceso a una posición lógica de un archivo.
struct ResultadoAcceso {
    long long offset;          // posición lógica en bytes dentro del archivo
    long long bloqueLogico;    // número de bloque lógico que contiene el offset
    long long desplazamiento;  // byte dentro del bloque
    int bloqueFisico;          // bloque del disco donde está el dato
    int accesos;               // lecturas de disco necesarias para llegar a él
    vector<int> recorrido;     // bloques leídos, en orden
};

#endif
