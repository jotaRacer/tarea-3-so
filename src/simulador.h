// simulador.h
// Ciclo principal: un tick por segundo.
//   - cada 2 s se crea un archivo
//   - desde t = 30 s, cada 5 s se elimina un archivo y se accede a una posición
// Orden dentro de un mismo segundo: eliminar -> acceder -> crear.

#ifndef SIMULADOR_H
#define SIMULADOR_H

#include "config.h"
#include "disco.h"
#include "archivos.h"
#include "estadisticas.h"

struct Simulacion {
    Config config;
    Disco disco;
    TablaArchivos tabla;
    Estadisticas stats;
    mt19937 rng;
    int tiempo;   // segundo actual de la simulación
};

void inicializarSimulacion(Simulacion& s, const Config& c);
bool eventoCrear(Simulacion& s);      // false si el archivo no cabe (fin de la simulación)
void eventoEliminar(Simulacion& s);
void eventoAcceder(Simulacion& s);
void ejecutarSimulacion(Simulacion& s);

#endif
