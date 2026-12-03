// main.cpp
// Simulador de asignación de archivos en almacenamiento secundario
// (contigua, enlazada e indexada). Tarea 3 - Sistemas Operativos.

#include "config.h"
#include "simulador.h"
#include "estadisticas.h"

int main(int argc, char* argv[]) {
    Config config = leerConfiguracion(argc, argv);
    mostrarConfiguracion(config);

    Simulacion sim;
    inicializarSimulacion(sim, config);
    ejecutarSimulacion(sim);
    mostrarEstadisticasFinales(sim.stats, sim.disco, sim.tabla, sim.config);
    return 0;
}
