// asignacion.cpp

#include "asignacion.h"
#include "contigua.h"
#include "enlazada.h"
#include "indexada.h"

int bytesUtilesPorBloque(int tamBloque, Mecanismo m) {
    if (m == ENLAZADA) return datosUtilesEnlazada(tamBloque);
    return tamBloque;
}

int bloquesNecesarios(long long tamBytes, int tamBloque, Mecanismo m) {
    switch (m) {
        case CONTIGUA: return bloquesNecesariosContigua(tamBytes, tamBloque);
        case ENLAZADA: return bloquesNecesariosEnlazada(tamBytes, tamBloque);
        case INDEXADA:
            return bloquesDatosIndexada(tamBytes, tamBloque) + bloquesIndiceIndexada(tamBytes, tamBloque);
    }
    return 0;
}

ResultadoAsignacion asignarArchivo(Disco& d, Archivo& a, Mecanismo m) {
    switch (m) {
        case CONTIGUA: return asignarContigua(d, a);
        case ENLAZADA: return asignarEnlazada(d, a);
        case INDEXADA: return asignarIndexada(d, a);
    }
    return SIN_ESPACIO;
}

// Libera todos los bloques del archivo (datos e índices), sea cual sea el mecanismo.
void liberarArchivo(Disco& d, const Archivo& a) {
    for (int b : a.bloquesDatos) liberarBloque(d, b);
    for (int b : a.bloquesIndice) liberarBloque(d, b);
}

ResultadoAcceso accederPosicion(const Disco& d, const Archivo& a, long long offset, Mecanismo m) {
    switch (m) {
        case CONTIGUA: return accederContigua(d, a, offset);
        case ENLAZADA: return accederEnlazada(d, a, offset);
        case INDEXADA: return accederIndexada(d, a, offset);
    }
    return ResultadoAcceso();
}

// Accesos necesarios para llegar a un bloque lógico (fórmula, sin recorrer el disco).
int accesosBloqueLogico(const Archivo& a, long long bloqueLogico, int tamBloque, Mecanismo m) {
    switch (m) {
        case CONTIGUA: return accesosContigua(bloqueLogico);
        case ENLAZADA: return accesosEnlazada(bloqueLogico);
        case INDEXADA: return accesosIndexada(bloqueLogico, tamBloque, (int) a.bloquesIndice.size());
    }
    return 0;
}
