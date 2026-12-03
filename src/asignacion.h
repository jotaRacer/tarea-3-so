// asignacion.h
// Punto de entrada común: delega en contigua, enlazada o indexada según el
// mecanismo elegido, para que el simulador no dependa de cada uno.

#ifndef ASIGNACION_H
#define ASIGNACION_H

#include "disco.h"
#include "archivos.h"

int bytesUtilesPorBloque(int tamBloque, Mecanismo m);
int bloquesNecesarios(long long tamBytes, int tamBloque, Mecanismo m);   // incluye índices
ResultadoAsignacion asignarArchivo(Disco& d, Archivo& a, Mecanismo m);
void liberarArchivo(Disco& d, const Archivo& a);
ResultadoAcceso accederPosicion(const Disco& d, const Archivo& a, long long offset, Mecanismo m);
int accesosBloqueLogico(const Archivo& a, long long bloqueLogico, int tamBloque, Mecanismo m);

#endif
