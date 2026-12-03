// indexada.h
// Asignación indexada: cada archivo tiene un bloque índice con punteros a sus
// bloques de datos. Si un índice no alcanza, se encadenan bloques índice
// (el último puntero de cada índice apunta al siguiente índice).
// Entrada de directorio: primer bloque índice.

#ifndef INDEXADA_H
#define INDEXADA_H

#include "disco.h"
#include "archivos.h"

int punterosPorIndice(int tamBloque);
int entradasPorIndice(int tamBloque, int cantidadIndices);
int bloquesDatosIndexada(long long tamBytes, int tamBloque);
int bloquesIndiceIndexada(long long tamBytes, int tamBloque);
ResultadoAsignacion asignarIndexada(Disco& d, Archivo& a);
ResultadoAcceso accederIndexada(const Disco& d, const Archivo& a, long long offset);
int accesosIndexada(long long bloqueLogico, int tamBloque, int cantidadIndices);

#endif
