// estadisticas.h
// Contadores acumulados durante la simulación y reporte final.

#ifndef ESTADISTICAS_H
#define ESTADISTICAS_H

#include "config.h"
#include "disco.h"
#include "archivos.h"

struct Estadisticas {
    int creados;
    int eliminados;
    int accesosSimulados;     // cantidad de eventos de acceso
    long long sumaAccesos;    // lecturas de disco totales en esos eventos
    int maxAccesos;
    int muestrasFrag;
    double sumaFrag;
    double maxFrag;
    int tiempoFinal;
    string motivoFin;
};

void inicializarEstadisticas(Estadisticas& e);
void registrarCreacion(Estadisticas& e);
void registrarEliminacion(Estadisticas& e);
void registrarAcceso(Estadisticas& e, int accesos);
void registrarFragmentacion(Estadisticas& e, double fragExterna);
void mostrarEstadisticasFinales(const Estadisticas& e, const Disco& d, const TablaArchivos& t, const Config& c);

#endif
