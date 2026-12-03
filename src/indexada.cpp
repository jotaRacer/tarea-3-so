// indexada.cpp

#include "indexada.h"

int punterosPorIndice(int tamBloque) {
    return tamBloque / TAM_PUNTERO;
}

// Punteros a datos que caben en cada bloque índice. Con un único índice se
// usan todos; si hay una cadena, cada índice reserva uno para el siguiente.
int entradasPorIndice(int tamBloque, int cantidadIndices) {
    int p = punterosPorIndice(tamBloque);
    return (cantidadIndices <= 1) ? p : p - 1;
}

int bloquesDatosIndexada(long long tamBytes, int tamBloque) {
    return (int) ((tamBytes + tamBloque - 1) / tamBloque);
}

int bloquesIndiceIndexada(long long tamBytes, int tamBloque) {
    int datos = bloquesDatosIndexada(tamBytes, tamBloque);
    int p = punterosPorIndice(tamBloque);
    if (datos <= p) return 1;
    int capacidad = p - 1;
    return (datos + capacidad - 1) / capacidad;
}

ResultadoAsignacion asignarIndexada(Disco& d, Archivo& a) {
    int datos = bloquesDatosIndexada(a.tamBytes, d.tamBloque);
    int indices = bloquesIndiceIndexada(a.tamBytes, d.tamBloque);
    int total = datos + indices;
    if (total > d.libres) return SIN_ESPACIO;

    vector<int> bloques = buscarBloquesLibres(d, total);

    // Primero los bloques índice, encadenados entre sí.
    for (int i = 0; i < indices; i++) {
        ocuparBloque(d, bloques[i], a.id, BLOQUE_INDICE);
        d.siguiente[bloques[i]] = (i + 1 < indices) ? bloques[i + 1] : FIN_CADENA;
        a.bloquesIndice.push_back(bloques[i]);
    }
    // Luego los bloques de datos.
    for (int i = 0; i < datos; i++) {
        ocuparBloque(d, bloques[indices + i], a.id, BLOQUE_DATOS);
        a.bloquesDatos.push_back(bloques[indices + i]);
    }
    // Se escriben los punteros a datos dentro de cada índice.
    int capacidad = entradasPorIndice(d.tamBloque, indices);
    a.entradasIndice.assign(indices, vector<int>());
    for (int i = 0; i < datos; i++)
        a.entradasIndice[i / capacidad].push_back(a.bloquesDatos[i]);
    return ASIGNADO;
}

// Se lee el primer índice; si el bloque lógico está en el índice k, se siguen
// k punteros de la cadena de índices; finalmente se lee el bloque de datos.
ResultadoAcceso accederIndexada(const Disco& d, const Archivo& a, long long offset) {
    ResultadoAcceso r;
    r.offset = offset;
    r.bloqueLogico = offset / d.tamBloque;
    r.desplazamiento = offset % d.tamBloque;

    int capacidad = entradasPorIndice(d.tamBloque, (int) a.bloquesIndice.size());
    int k = (int) (r.bloqueLogico / capacidad);     // índice que contiene la entrada
    int posicion = (int) (r.bloqueLogico % capacidad);

    int actual = a.bloquesIndice.front();          // dato de la entrada de directorio
    r.recorrido.push_back(actual);
    for (int i = 0; i < k; i++) {
        actual = d.siguiente[actual];
        r.recorrido.push_back(actual);
    }
    r.bloqueFisico = a.entradasIndice[k][posicion];
    r.recorrido.push_back(r.bloqueFisico);
    r.accesos = (int) r.recorrido.size();
    return r;
}

int accesosIndexada(long long bloqueLogico, int tamBloque, int cantidadIndices) {
    int capacidad = entradasPorIndice(tamBloque, cantidadIndices);
    return (int) (bloqueLogico / capacidad) + 2;
}
