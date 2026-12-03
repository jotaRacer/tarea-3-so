// archivos.cpp

#include "archivos.h"

void inicializarTabla(TablaArchivos& t) {
    t.archivos.clear();
    t.siguienteId = 1;
}

Archivo nuevoArchivo(TablaArchivos& t, long long tamBytes, int tiempo) {
    Archivo a;
    a.id = t.siguienteId++;
    a.nombre = "F" + to_string(a.id);
    a.tamBytes = tamBytes;
    a.creadoEn = tiempo;
    return a;
}

void agregarArchivo(TablaArchivos& t, const Archivo& a) {
    t.archivos.push_back(a);
}

void quitarArchivo(TablaArchivos& t, int posicion) {
    t.archivos.erase(t.archivos.begin() + posicion);
}

int elegirArchivoAleatorio(const TablaArchivos& t, mt19937& rng) {
    if (t.archivos.empty()) return -1;
    uniform_int_distribution<int> dist(0, (int) t.archivos.size() - 1);
    return dist(rng);
}

int totalBloquesArchivo(const Archivo& a) {
    return (int) (a.bloquesDatos.size() + a.bloquesIndice.size());
}

long long bytesAlmacenados(const TablaArchivos& t) {
    long long total = 0;
    for (const Archivo& a : t.archivos) total += a.tamBytes;
    return total;
}
