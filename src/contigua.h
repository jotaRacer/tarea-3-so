// contigua.h
// Asignación contigua: el archivo ocupa bloques consecutivos (estrategia first-fit).
// Entrada de directorio: (inicio, largo). Sin punteros.

#ifndef CONTIGUA_H
#define CONTIGUA_H

#include "disco.h"
#include "archivos.h"

int bloquesNecesariosContigua(long long tamBytes, int tamBloque);
int buscarHuecoFirstFit(const Disco& d, int cantidad);   // -1 si no hay hueco
ResultadoAsignacion asignarContigua(Disco& d, Archivo& a);
ResultadoAcceso accederContigua(const Disco& d, const Archivo& a, long long offset);
int accesosContigua(long long bloqueLogico);

#endif
