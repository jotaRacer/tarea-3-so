// contigua.cpp

#include "contigua.h"

int bloquesNecesariosContigua(long long tamBytes, int tamBloque) {
    return (int) ((tamBytes + tamBloque - 1) / tamBloque);
}

// First-fit: primer hueco con al menos "cantidad" bloques libres consecutivos.
int buscarHuecoFirstFit(const Disco& d, int cantidad) {
    int largo = 0;
    for (int b = 0; b < d.totalBloques; b++) {
        if (estaLibre(d, b)) {
            largo++;
            if (largo == cantidad) return b - cantidad + 1;
        } else {
            largo = 0;
        }
    }
    return -1;
}

ResultadoAsignacion asignarContigua(Disco& d, Archivo& a) {
    int necesarios = bloquesNecesariosContigua(a.tamBytes, d.tamBloque);
    if (necesarios > d.libres) return SIN_ESPACIO;

    int inicio = buscarHuecoFirstFit(d, necesarios);
    if (inicio == -1) return FRAGMENTACION_EXTERNA;   // hay espacio, pero no contiguo

    for (int i = 0; i < necesarios; i++) {
        ocuparBloque(d, inicio + i, a.id, BLOQUE_DATOS);
        a.bloquesDatos.push_back(inicio + i);
    }
    return ASIGNADO;
}

// Acceso directo: bloque físico = inicio + bloque lógico. Una sola lectura.
ResultadoAcceso accederContigua(const Disco& d, const Archivo& a, long long offset) {
    ResultadoAcceso r;
    r.offset = offset;
    r.bloqueLogico = offset / d.tamBloque;
    r.desplazamiento = offset % d.tamBloque;

    int inicio = a.bloquesDatos.front();   // dato de la entrada de directorio
    r.bloqueFisico = inicio + (int) r.bloqueLogico;
    r.accesos = accesosContigua(r.bloqueLogico);
    r.recorrido.push_back(r.bloqueFisico);
    return r;
}

int accesosContigua(long long /*bloqueLogico*/) {
    return 1;
}
