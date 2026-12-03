// fragmentacion.cpp

#include "fragmentacion.h"
#include "asignacion.h"

// Fragmentación externa = fracción del espacio libre que NO está en el mayor
// hueco. Solo afecta a la asignación contigua: en enlazada e indexada cualquier
// bloque libre sirve, por lo que es 0 por definición (igual se informan los huecos).
EstadoFragmentacion calcularFragmentacion(const Disco& d, Mecanismo m) {
    EstadoFragmentacion e;
    vector<Hueco> huecos = listarHuecos(d);
    e.libres = d.libres;
    e.huecos = (int) huecos.size();
    e.mayorHueco = 0;
    for (const Hueco& h : huecos) e.mayorHueco = max(e.mayorHueco, h.largo);

    if (m == CONTIGUA && e.libres > 0)
        e.externa = 1.0 - (double) e.mayorHueco / e.libres;
    else
        e.externa = 0.0;
    return e;
}

// Bytes reservados en bloques de datos que el archivo no alcanza a usar.
long long fragmentacionInterna(const Disco& d, const TablaArchivos& t, Mecanismo m) {
    long long util = bytesUtilesPorBloque(d.tamBloque, m);
    long long total = 0;
    for (const Archivo& a : t.archivos)
        total += (long long) a.bloquesDatos.size() * util - a.tamBytes;
    return total;
}
