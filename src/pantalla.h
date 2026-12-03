// pantalla.h
// Todo lo que se muestra en la terminal: mapa del disco, tabla de archivos
// y formatos de números/listas.

#ifndef PANTALLA_H
#define PANTALLA_H

#include "disco.h"
#include "archivos.h"
#include "fragmentacion.h"

char simboloArchivo(int id);
string porcentaje(double fraccion);
string formatearTamano(long long bytes);
string listaBloques(const vector<int>& bloques, const string& separador = ", ", int maximo = 12);
string describirUbicacion(const Archivo& a, Mecanismo m);
void mostrarLeyenda();
void mostrarMapa(const Disco& d, const EstadoFragmentacion& e);
void mostrarTabla(const TablaArchivos& t, Mecanismo m);

#endif
