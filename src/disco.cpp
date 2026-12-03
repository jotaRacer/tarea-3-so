// disco.cpp

#include "disco.h"

void inicializarDisco(Disco& d, long long discoMB, long long bloqueKB) {
    d.tamBloque = (int) (bloqueKB * 1024);
    d.totalBloques = (int) ((discoMB * 1024) / bloqueKB);
    d.libres = d.totalBloques;
    d.dueno.assign(d.totalBloques, LIBRE);
    d.tipo.assign(d.totalBloques, BLOQUE_LIBRE);
    d.siguiente.assign(d.totalBloques, FIN_CADENA);
}

bool estaLibre(const Disco& d, int bloque) {
    return d.dueno[bloque] == LIBRE;
}

void ocuparBloque(Disco& d, int bloque, int idArchivo, char tipo) {
    if (!estaLibre(d, bloque)) return;
    d.dueno[bloque] = idArchivo;
    d.tipo[bloque] = tipo;
    d.siguiente[bloque] = FIN_CADENA;
    d.libres--;
}

void liberarBloque(Disco& d, int bloque) {
    if (estaLibre(d, bloque)) return;
    d.dueno[bloque] = LIBRE;
    d.tipo[bloque] = BLOQUE_LIBRE;
    d.siguiente[bloque] = FIN_CADENA;
    d.libres++;
}

int bloquesOcupados(const Disco& d) {
    return d.totalBloques - d.libres;
}

int contarBloquesTipo(const Disco& d, char tipo) {
    int total = 0;
    for (char t : d.tipo)
        if (t == tipo) total++;
    return total;
}

// Devuelve los primeros "cantidad" bloques libres, recorriendo el disco en orden.
// Si no hay suficientes, devuelve los que encontró.
vector<int> buscarBloquesLibres(const Disco& d, int cantidad) {
    vector<int> encontrados;
    for (int b = 0; b < d.totalBloques && (int) encontrados.size() < cantidad; b++)
        if (estaLibre(d, b)) encontrados.push_back(b);
    return encontrados;
}

// Lista las secuencias maximales de bloques libres consecutivos.
vector<Hueco> listarHuecos(const Disco& d) {
    vector<Hueco> huecos;
    int b = 0;
    while (b < d.totalBloques) {
        if (!estaLibre(d, b)) {
            b++;
            continue;
        }
        Hueco h;
        h.inicio = b;
        while (b < d.totalBloques && estaLibre(d, b)) b++;
        h.largo = b - h.inicio;
        huecos.push_back(h);
    }
    return huecos;
}
