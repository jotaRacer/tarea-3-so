// disco.h
// Disco lógico dividido en bloques: registro de bloques libres/ocupados,
// dueño de cada bloque y el puntero almacenado en él.

#ifndef DISCO_H
#define DISCO_H

#include "common.h"

const char BLOQUE_LIBRE = '.';
const char BLOQUE_DATOS = 'D';
const char BLOQUE_INDICE = 'I';

struct Hueco {
    int inicio;
    int largo;
};

struct Disco {
    int totalBloques;
    int tamBloque;          // bytes por bloque
    int libres;             // cantidad de bloques libres
    vector<int> dueno;      // id del archivo que ocupa el bloque, o LIBRE
    vector<char> tipo;      // BLOQUE_LIBRE, BLOQUE_DATOS o BLOQUE_INDICE
    vector<int> siguiente;  // puntero guardado en el bloque (FIN_CADENA si no hay)
};

void inicializarDisco(Disco& d, long long discoMB, long long bloqueKB);
bool estaLibre(const Disco& d, int bloque);
void ocuparBloque(Disco& d, int bloque, int idArchivo, char tipo);
void liberarBloque(Disco& d, int bloque);
int bloquesOcupados(const Disco& d);
int contarBloquesTipo(const Disco& d, char tipo);
vector<int> buscarBloquesLibres(const Disco& d, int cantidad);
vector<Hueco> listarHuecos(const Disco& d);

#endif
