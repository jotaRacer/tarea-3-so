// config.cpp
// Los parámetros del disco se piden por entrada estándar (input).
// Opciones de línea de comandos (opcionales):
//   -s <semilla>    fija la semilla aleatoria (simulación reproducible)
//   -x <velocidad>  acelera el reloj (ej: -x 10 => 1 segundo simulado = 0,1 s real)

#include "config.h"
#include <unistd.h>
#include <cstdlib>
#include <ctime>
#include <cctype>

static const long long MAX_BLOQUES = 4194304;     // límite para no agotar memoria
static const long long MAX_BLOQUE_KB = 1048576;   // 1 GB por bloque como máximo

string nombreMecanismo(Mecanismo m) {
    switch (m) {
        case CONTIGUA: return "contigua";
        case ENLAZADA: return "enlazada";
        case INDEXADA: return "indexada";
    }
    return "desconocido";
}

static string recortar(const string& s) {
    size_t inicio = s.find_first_not_of(" \t\r\n");
    if (inicio == string::npos) return "";
    size_t fin = s.find_last_not_of(" \t\r\n");
    return s.substr(inicio, fin - inicio + 1);
}

// Lee una línea de stdin. Si la entrada viene de un pipe, la repite en
// pantalla para que el registro de la ejecución sea legible.
static string leerLinea(const string& mensaje) {
    cout << mensaje << flush;
    string linea;
    if (!getline(cin, linea)) {
        cerr << "\nError: la entrada terminó antes de completar la configuración.\n";
        exit(1);
    }
    if (!isatty(STDIN_FILENO)) cout << linea << "\n";
    return recortar(linea);
}

static long long leerEntero(const string& mensaje, long long minimo, long long maximo) {
    while (true) {
        string linea = leerLinea(mensaje);
        try {
            size_t pos = 0;
            long long valor = stoll(linea, &pos);
            if (pos == linea.size() && valor >= minimo && valor <= maximo) return valor;
        } catch (...) {
        }
        cout << "  Valor inválido: ingrese un entero entre " << minimo << " y " << maximo << ".\n";
    }
}

static Mecanismo leerMecanismo() {
    while (true) {
        string s = leerLinea("Mecanismo de asignación [1] contigua  [2] enlazada  [3] indexada: ");
        for (char& ch : s) ch = (char) tolower((unsigned char) ch);
        if (s == "1" || s == "contigua") return CONTIGUA;
        if (s == "2" || s == "enlazada") return ENLAZADA;
        if (s == "3" || s == "indexada") return INDEXADA;
        cout << "  Opción inválida: escriba 1, 2, 3 o el nombre del mecanismo.\n";
    }
}

static void mostrarAyuda(const char* programa) {
    cout << "Uso: " << programa << " [-s semilla] [-x velocidad]\n"
         << "  -s semilla    semilla del generador aleatorio (por defecto: la hora actual)\n"
         << "  -x velocidad  factor de aceleración del reloj (por defecto 1 = tiempo real)\n"
         << "Los parámetros del disco se ingresan por teclado al iniciar.\n";
}

Config leerConfiguracion(int argc, char* argv[]) {
    Config c;
    c.semilla = (unsigned int) time(nullptr);
    c.velocidad = 1.0;

    int opcion;
    while ((opcion = getopt(argc, argv, "s:x:h")) != -1) {
        switch (opcion) {
            case 's':
                c.semilla = (unsigned int) strtoul(optarg, nullptr, 10);
                break;
            case 'x':
                c.velocidad = atof(optarg);
                if (c.velocidad <= 0) {
                    cerr << "Error: la velocidad debe ser mayor que 0.\n";
                    exit(1);
                }
                break;
            case 'h':
                mostrarAyuda(argv[0]);
                exit(0);
            default:
                mostrarAyuda(argv[0]);
                exit(1);
        }
    }

    cout << "=== Configuración de la simulación ===\n";
    c.discoMB = leerEntero("Tamaño del disco (MB): ", 1, 1048576);
    long long discoKB = c.discoMB * 1024;

    while (true) {
        c.bloqueKB = leerEntero("Tamaño de bloque (KB): ", 1, min(discoKB, MAX_BLOQUE_KB));
        long long bloques = discoKB / c.bloqueKB;
        if (bloques > MAX_BLOQUES) {
            cout << "  El disco quedaría con " << bloques << " bloques (máximo " << MAX_BLOQUES
                 << "). Use un bloque más grande.\n";
            continue;
        }
        if (discoKB % c.bloqueKB != 0) {
            cout << "  Aviso: los últimos " << discoKB % c.bloqueKB
                 << " KB no completan un bloque y no se usarán.\n";
        }
        break;
    }

    c.mecanismo = leerMecanismo();
    c.minKB = leerEntero("Tamaño mínimo de archivo (KB): ", 1, discoKB);
    c.maxKB = leerEntero("Tamaño máximo de archivo (KB): ", c.minKB, discoKB);
    return c;
}

void mostrarConfiguracion(const Config& c) {
    long long tamBloque = c.bloqueKB * 1024;
    long long bloques = (c.discoMB * 1024) / c.bloqueKB;
    cout << "\n=== Parámetros ===\n"
         << "Disco              : " << c.discoMB << " MB = " << bloques << " bloques de "
         << c.bloqueKB << " KB (" << tamBloque << " B)\n"
         << "Mecanismo          : " << nombreMecanismo(c.mecanismo) << "\n"
         << "Tamaño de archivos : " << c.minKB << " - " << c.maxKB << " KB\n"
         << "Tamaño de puntero  : " << TAM_PUNTERO << " B\n";
    if (c.mecanismo == ENLAZADA)
        cout << "Datos por bloque   : " << tamBloque - TAM_PUNTERO << " B (" << TAM_PUNTERO
             << " B se reservan para el puntero al siguiente)\n";
    if (c.mecanismo == INDEXADA)
        cout << "Punteros por índice: " << tamBloque / TAM_PUNTERO
             << " (si se encadenan índices, el último puntero apunta al siguiente índice)\n";
    cout << "Semilla            : " << c.semilla << "  (repetir con -s " << c.semilla << ")\n"
         << "Velocidad          : x" << c.velocidad << "\n";
}
