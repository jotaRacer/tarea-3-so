// config.h
// Lectura y validación de los parámetros de la simulación.

#ifndef CONFIG_H
#define CONFIG_H

#include "common.h"

struct Config {
    long long discoMB;      // tamaño del disco en MB
    long long bloqueKB;     // tamaño de bloque en KB
    Mecanismo mecanismo;    // contigua, enlazada o indexada
    long long minKB;        // tamaño mínimo de archivo (KB)
    long long maxKB;        // tamaño máximo de archivo (KB)
    unsigned int semilla;   // semilla del generador aleatorio
    double velocidad;       // factor de aceleración del reloj (1 = tiempo real)
};

string nombreMecanismo(Mecanismo m);
Config leerConfiguracion(int argc, char* argv[]);
void mostrarConfiguracion(const Config& c);

#endif
