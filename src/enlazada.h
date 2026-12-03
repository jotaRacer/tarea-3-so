// enlazada.h
// Asignación enlazada: cada bloque guarda un puntero (TAM_PUNTERO bytes) al
// siguiente bloque del archivo. Entrada de directorio: (inicio, fin).

#ifndef ENLAZADA_H
#define ENLAZADA_H

#include "disco.h"
#include "archivos.h"

int datosUtilesEnlazada(int tamBloque);
int bloquesNecesariosEnlazada(long long tamBytes, int tamBloque);
ResultadoAsignacion asignarEnlazada(Disco& d, Archivo& a);
ResultadoAcceso accederEnlazada(const Disco& d, const Archivo& a, long long offset);
int accesosEnlazada(long long bloqueLogico);

#endif
