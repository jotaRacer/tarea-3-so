// fragmentacion.h
// Cálculo de fragmentación externa (huecos) e interna (espacio perdido en el
// último bloque de cada archivo).

#ifndef FRAGMENTACION_H
#define FRAGMENTACION_H

#include "disco.h"
#include "archivos.h"

struct EstadoFragmentacion {
    int libres;        // bloques libres
    int huecos;        // cantidad de secuencias de bloques libres
    int mayorHueco;    // largo del hueco más grande
    double externa;    // 0..1 = 1 - mayorHueco / libres (solo contigua)
};

EstadoFragmentacion calcularFragmentacion(const Disco& d, Mecanismo m);
long long fragmentacionInterna(const Disco& d, const TablaArchivos& t, Mecanismo m);

#endif
