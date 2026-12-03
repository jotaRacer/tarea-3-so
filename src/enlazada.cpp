// enlazada.cpp

#include "enlazada.h"

// Cada bloque reserva TAM_PUNTERO bytes para el puntero al siguiente.
int datosUtilesEnlazada(int tamBloque) {
    return tamBloque - TAM_PUNTERO;
}

int bloquesNecesariosEnlazada(long long tamBytes, int tamBloque) {
    long long util = datosUtilesEnlazada(tamBloque);
    return (int) ((tamBytes + util - 1) / util);
}

// Toma los primeros bloques libres del disco (no necesitan ser contiguos)
// y los encadena escribiendo el puntero "siguiente" en cada uno.
ResultadoAsignacion asignarEnlazada(Disco& d, Archivo& a) {
    int necesarios = bloquesNecesariosEnlazada(a.tamBytes, d.tamBloque);
    if (necesarios > d.libres) return SIN_ESPACIO;

    vector<int> bloques = buscarBloquesLibres(d, necesarios);
    for (int i = 0; i < necesarios; i++) {
        ocuparBloque(d, bloques[i], a.id, BLOQUE_DATOS);
        d.siguiente[bloques[i]] = (i + 1 < necesarios) ? bloques[i + 1] : FIN_CADENA;
    }
    a.bloquesDatos = bloques;
    return ASIGNADO;
}

// Acceso secuencial: se parte del bloque inicial y se siguen los punteros
// guardados en el disco. Para llegar al bloque lógico n se leen n + 1 bloques.
ResultadoAcceso accederEnlazada(const Disco& d, const Archivo& a, long long offset) {
    int util = datosUtilesEnlazada(d.tamBloque);
    ResultadoAcceso r;
    r.offset = offset;
    r.bloqueLogico = offset / util;
    r.desplazamiento = offset % util;

    int actual = a.bloquesDatos.front();   // dato de la entrada de directorio
    r.recorrido.push_back(actual);
    for (long long i = 0; i < r.bloqueLogico; i++) {
        actual = d.siguiente[actual];
        r.recorrido.push_back(actual);
    }
    r.bloqueFisico = actual;
    r.accesos = (int) r.recorrido.size();
    return r;
}

int accesosEnlazada(long long bloqueLogico) {
    return (int) (bloqueLogico + 1);
}
