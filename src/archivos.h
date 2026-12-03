// archivos.h
// Archivos simulados y la tabla (directorio) que los registra.

#ifndef ARCHIVOS_H
#define ARCHIVOS_H

#include "common.h"

struct Archivo {
    int id;
    string nombre;
    long long tamBytes;
    int creadoEn;                       // segundo de la simulación en que se creó
    vector<int> bloquesDatos;           // bloque lógico i -> bloquesDatos[i]
    vector<int> bloquesIndice;          // solo indexada: cadena de bloques índice
    vector<vector<int>> entradasIndice; // solo indexada: punteros guardados en cada índice
};

struct TablaArchivos {
    vector<Archivo> archivos;
    int siguienteId;
};

void inicializarTabla(TablaArchivos& t);
Archivo nuevoArchivo(TablaArchivos& t, long long tamBytes, int tiempo);
void agregarArchivo(TablaArchivos& t, const Archivo& a);
void quitarArchivo(TablaArchivos& t, int posicion);
int elegirArchivoAleatorio(const TablaArchivos& t, mt19937& rng);   // -1 si está vacía
int totalBloquesArchivo(const Archivo& a);
long long bytesAlmacenados(const TablaArchivos& t);

#endif
