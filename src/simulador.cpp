// simulador.cpp

#include "simulador.h"
#include "asignacion.h"
#include "fragmentacion.h"
#include "pantalla.h"
#include <thread>
#include <chrono>
#include <csignal>

static const int PERIODO_CREACION = 2;
static const int INICIO_ELIMINACION = 30;
static const int PERIODO_ELIMINACION = 5;
static const int PERIODO_TABLA = 10;

static volatile sig_atomic_t interrumpido = 0;

static void manejarSigint(int) {
    interrumpido = 1;
}

static string prefijo(const Simulacion& s) {
    ostringstream out;
    out << "[t=" << setw(4) << s.tiempo << "s] ";
    return out.str();
}

void inicializarSimulacion(Simulacion& s, const Config& c) {
    s.config = c;
    inicializarDisco(s.disco, c.discoMB, c.bloqueKB);
    inicializarTabla(s.tabla);
    inicializarEstadisticas(s.stats);
    s.rng.seed(c.semilla);
    s.tiempo = 0;
}

bool eventoCrear(Simulacion& s) {
    Mecanismo m = s.config.mecanismo;
    uniform_int_distribution<long long> distTam(s.config.minKB * 1024, s.config.maxKB * 1024);
    long long tam = distTam(s.rng);

    Archivo a = nuevoArchivo(s.tabla, tam, s.tiempo);
    int necesarios = bloquesNecesarios(tam, s.disco.tamBloque, m);
    ResultadoAsignacion r = asignarArchivo(s.disco, a, m);

    if (r != ASIGNADO) {
        EstadoFragmentacion e = calcularFragmentacion(s.disco, m);
        ostringstream motivo;
        if (r == SIN_ESPACIO) {
            motivo << "sin espacio: " << a.nombre << " (" << tam << " B) necesita " << necesarios
                   << " bloques y solo quedan " << s.disco.libres << " libres";
        } else {
            motivo << "fragmentación externa: " << a.nombre << " (" << tam << " B) necesita "
                   << necesarios << " bloques contiguos; hay " << e.libres
                   << " libres pero el mayor hueco es de " << e.mayorHueco;
        }
        s.stats.motivoFin = motivo.str();
        cout << prefijo(s) << "CREAR    NO SE PUDO ASIGNAR -> " << s.stats.motivoFin << "\n";
        return false;
    }

    agregarArchivo(s.tabla, a);
    registrarCreacion(s.stats);
    cout << prefijo(s) << "CREAR    " << a.nombre << " [" << simboloArchivo(a.id) << "] "
         << formatearTamano(tam) << " -> " << a.bloquesDatos.size() << " bloques de datos";
    if (!a.bloquesIndice.empty()) cout << " + " << a.bloquesIndice.size() << " índice";
    cout << "\n" << string(11, ' ') << describirUbicacion(a, m) << "\n";
    return true;
}

void eventoEliminar(Simulacion& s) {
    int i = elegirArchivoAleatorio(s.tabla, s.rng);
    if (i < 0) {
        cout << prefijo(s) << "ELIMINAR (no hay archivos en disco)\n";
        return;
    }
    // Se copia el archivo antes de quitarlo de la tabla.
    Archivo a = s.tabla.archivos[i];
    liberarArchivo(s.disco, a);
    quitarArchivo(s.tabla, i);
    registrarEliminacion(s.stats);

    vector<int> liberados = a.bloquesIndice;
    liberados.insert(liberados.end(), a.bloquesDatos.begin(), a.bloquesDatos.end());
    cout << prefijo(s) << "ELIMINAR " << a.nombre << " [" << simboloArchivo(a.id) << "] -> libera "
         << liberados.size() << " bloques: " << listaBloques(liberados) << "\n";
}

void eventoAcceder(Simulacion& s) {
    int i = elegirArchivoAleatorio(s.tabla, s.rng);
    if (i < 0) {
        cout << prefijo(s) << "ACCESO   (no hay archivos en disco)\n";
        return;
    }
    const Archivo& a = s.tabla.archivos[i];
    uniform_int_distribution<long long> distOffset(0, a.tamBytes - 1);
    long long offset = distOffset(s.rng);

    ResultadoAcceso r = accederPosicion(s.disco, a, offset, s.config.mecanismo);
    registrarAcceso(s.stats, r.accesos);

    string sangria(11, ' ');
    cout << prefijo(s) << "ACCESO   " << a.nombre << " [" << simboloArchivo(a.id) << "] ("
         << a.tamBytes << " B) posición lógica " << r.offset << " B\n"
         << sangria << "bloque lógico " << r.bloqueLogico << ", desplazamiento " << r.desplazamiento
         << " B -> bloque físico " << r.bloqueFisico << "\n"
         << sangria << "accesos a disco: " << r.accesos
         << " | recorrido: " << listaBloques(r.recorrido, " -> ") << "\n";
}

void ejecutarSimulacion(Simulacion& s) {
    signal(SIGINT, manejarSigint);
    chrono::milliseconds pausa((long long) (1000.0 / s.config.velocidad));

    cout << "\n=== Simulación iniciada (Ctrl+C para terminar antes) ===\n";
    mostrarLeyenda();

    for (s.tiempo = 0;; s.tiempo++) {
        if (interrumpido) {
            s.stats.motivoFin = "interrumpida por el usuario (Ctrl+C)";
            break;
        }

        bool huboEvento = false;
        bool continuar = true;

        if (s.tiempo >= INICIO_ELIMINACION && s.tiempo % PERIODO_ELIMINACION == 0) {
            eventoEliminar(s);
            eventoAcceder(s);
            huboEvento = true;
        }
        if (s.tiempo % PERIODO_CREACION == 0) {
            continuar = eventoCrear(s);
            huboEvento = true;
        }

        if (huboEvento) {
            EstadoFragmentacion e = calcularFragmentacion(s.disco, s.config.mecanismo);
            registrarFragmentacion(s.stats, e.externa);
            mostrarMapa(s.disco, e);
        }
        if (continuar && s.tiempo > 0 && s.tiempo % PERIODO_TABLA == 0)
            mostrarTabla(s.tabla, s.config.mecanismo);

        if (!continuar) break;
        cout << flush;
        this_thread::sleep_for(pausa);
    }
    s.stats.tiempoFinal = s.tiempo;
    mostrarTabla(s.tabla, s.config.mecanismo);
}
