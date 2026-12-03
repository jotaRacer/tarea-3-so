// estadisticas.cpp

#include "estadisticas.h"
#include "asignacion.h"
#include "fragmentacion.h"
#include "pantalla.h"

void inicializarEstadisticas(Estadisticas& e) {
    e.creados = 0;
    e.eliminados = 0;
    e.accesosSimulados = 0;
    e.sumaAccesos = 0;
    e.maxAccesos = 0;
    e.muestrasFrag = 0;
    e.sumaFrag = 0.0;
    e.maxFrag = 0.0;
    e.tiempoFinal = 0;
    e.motivoFin = "";
}

void registrarCreacion(Estadisticas& e) {
    e.creados++;
}

void registrarEliminacion(Estadisticas& e) {
    e.eliminados++;
}

void registrarAcceso(Estadisticas& e, int accesos) {
    e.accesosSimulados++;
    e.sumaAccesos += accesos;
    e.maxAccesos = max(e.maxAccesos, accesos);
}

void registrarFragmentacion(Estadisticas& e, double fragExterna) {
    e.muestrasFrag++;
    e.sumaFrag += fragExterna;
    e.maxFrag = max(e.maxFrag, fragExterna);
}

// Promedio de accesos para llegar a CADA bloque de datos de los archivos que
// quedan en el disco (no solo los accesos sorteados).
static double promedioAccesosTodosLosBloques(const Disco& d, const TablaArchivos& t, Mecanismo m) {
    long long suma = 0, bloques = 0;
    for (const Archivo& a : t.archivos) {
        for (long long n = 0; n < (long long) a.bloquesDatos.size(); n++) {
            suma += accesosBloqueLogico(a, n, d.tamBloque, m);
            bloques++;
        }
    }
    return bloques == 0 ? 0.0 : (double) suma / bloques;
}

void mostrarEstadisticasFinales(const Estadisticas& e, const Disco& d, const TablaArchivos& t, const Config& c) {
    Mecanismo m = c.mecanismo;
    EstadoFragmentacion frag = calcularFragmentacion(d, m);
    int ocupados = bloquesOcupados(d);
    int indices = contarBloquesTipo(d, BLOQUE_INDICE);
    int datos = contarBloquesTipo(d, BLOQUE_DATOS);
    long long almacenados = bytesAlmacenados(t);
    long long bytesOcupados = (long long) ocupados * d.tamBloque;

    long long overhead = 0;
    if (m == ENLAZADA) overhead = (long long) datos * TAM_PUNTERO;
    if (m == INDEXADA) overhead = (long long) indices * d.tamBloque;

    cout << "\n================ ESTADÍSTICAS FINALES ================\n";
    cout << "Motivo de término        : " << e.motivoFin << "\n";
    cout << "Tiempo simulado          : " << e.tiempoFinal << " s\n";
    cout << "Mecanismo                : " << nombreMecanismo(m) << "\n";

    cout << "\n-- Utilización del disco --\n";
    cout << "Bloques totales          : " << d.totalBloques << " de " << d.tamBloque << " B\n";
    cout << "Bloques ocupados         : " << ocupados << " (" << porcentaje((double) ocupados / d.totalBloques)
         << ")  datos: " << datos << "  índice: " << indices << "\n";
    cout << "Bloques libres           : " << d.libres << "\n";
    cout << "Datos almacenados        : " << formatearTamano(almacenados);
    if (bytesOcupados > 0)
        cout << "  (" << porcentaje((double) almacenados / bytesOcupados) << " del espacio ocupado)";
    cout << "\n";
    cout << "Overhead punteros/índices: " << formatearTamano(overhead) << "\n";
    cout << "Fragmentación interna    : " << formatearTamano(fragmentacionInterna(d, t, m)) << "\n";

    cout << "\n-- Archivos --\n";
    cout << "Creados                  : " << e.creados << "\n";
    cout << "Eliminados               : " << e.eliminados << "\n";
    cout << "En disco al terminar     : " << t.archivos.size() << "\n";

    cout << "\n-- Fragmentación externa --\n";
    cout << "Final                    : " << porcentaje(frag.externa) << "  (" << frag.huecos
         << " huecos, mayor hueco " << frag.mayorHueco << " bloques, " << frag.libres << " libres)\n";
    cout << "Promedio                 : "
         << porcentaje(e.muestrasFrag ? e.sumaFrag / e.muestrasFrag : 0.0) << "\n";
    cout << "Máxima                   : " << porcentaje(e.maxFrag) << "\n";
    if (m != CONTIGUA)
        cout << "  (En asignación " << nombreMecanismo(m) << " cualquier bloque libre sirve:"
             << " no existe fragmentación externa)\n";

    cout << "\n-- Accesos --\n";
    cout << "Accesos simulados        : " << e.accesosSimulados << "\n";
    cout << "Lecturas de disco totales: " << e.sumaAccesos << "\n";
    cout << "Promedio por acceso      : " << fixed << setprecision(2)
         << (e.accesosSimulados ? (double) e.sumaAccesos / e.accesosSimulados : 0.0) << "\n";
    cout << "Máximo en un acceso      : " << e.maxAccesos << "\n";
    cout << "Promedio sobre todos los bloques de los archivos en disco: "
         << promedioAccesosTodosLosBloques(d, t, m) << "\n";
    cout << "======================================================\n";
}
