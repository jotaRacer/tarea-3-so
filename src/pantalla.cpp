// pantalla.cpp

#include "pantalla.h"

static const string SIMBOLOS = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
static const int MAX_BLOQUES_MAPA = 1024;   // discos más grandes no se dibujan
static const int ANCHO_MAPA = 64;
static const string SANGRIA = "           ";

char simboloArchivo(int id) {
    return SIMBOLOS[(id - 1) % SIMBOLOS.size()];
}

string porcentaje(double fraccion) {
    ostringstream out;
    out << fixed << setprecision(2) << fraccion * 100 << "%";
    return out.str();
}

string formatearTamano(long long bytes) {
    ostringstream out;
    out << bytes << " B (" << fixed << setprecision(2) << bytes / 1024.0 << " KB)";
    return out.str();
}

// Lista los bloques; si son muchos muestra los primeros, "..." y el último.
string listaBloques(const vector<int>& bloques, const string& separador, int maximo) {
    ostringstream out;
    int n = (int) bloques.size();
    if (n <= maximo) {
        for (int i = 0; i < n; i++) out << (i ? separador : "") << bloques[i];
    } else {
        for (int i = 0; i < maximo - 1; i++) out << (i ? separador : "") << bloques[i];
        out << separador << "..." << separador << bloques.back() << " (" << n << " bloques)";
    }
    return out.str();
}

string describirUbicacion(const Archivo& a, Mecanismo m) {
    ostringstream out;
    switch (m) {
        case CONTIGUA:
            out << "inicio=" << a.bloquesDatos.front() << " largo=" << a.bloquesDatos.size()
                << " [" << a.bloquesDatos.front() << ".." << a.bloquesDatos.back() << "]";
            break;
        case ENLAZADA:
            out << "inicio=" << a.bloquesDatos.front() << " fin=" << a.bloquesDatos.back()
                << " cadena: " << listaBloques(a.bloquesDatos, "->");
            break;
        case INDEXADA:
            out << "índice: " << listaBloques(a.bloquesIndice, "->")
                << " | datos: " << listaBloques(a.bloquesDatos, ",");
            break;
    }
    return out.str();
}

void mostrarLeyenda() {
    cout << "Mapa del disco: '.' libre  '*' bloque índice  letra = bloque de datos del archivo"
         << " (columna Sim de la tabla)\n";
}

static char simboloBloque(const Disco& d, int b) {
    if (d.tipo[b] == BLOQUE_LIBRE) return '.';
    if (d.tipo[b] == BLOQUE_INDICE) return '*';
    return simboloArchivo(d.dueno[b]);
}

void mostrarMapa(const Disco& d, const EstadoFragmentacion& e) {
    if (d.totalBloques <= MAX_BLOQUES_MAPA) {
        for (int inicio = 0; inicio < d.totalBloques; inicio += ANCHO_MAPA) {
            int fin = min(inicio + ANCHO_MAPA, d.totalBloques);
            cout << SANGRIA << setw(5) << inicio << " |";
            for (int b = inicio; b < fin; b++) cout << simboloBloque(d, b);
            cout << "|\n";
        }
    }
    cout << SANGRIA << "libres " << e.libres << "/" << d.totalBloques
         << " | huecos " << e.huecos
         << " | mayor hueco " << e.mayorHueco
         << " | frag. externa " << porcentaje(e.externa) << "\n";
}

void mostrarTabla(const TablaArchivos& t, Mecanismo m) {
    cout << SANGRIA << "--- Tabla de archivos (" << t.archivos.size() << ") ---\n";
    cout << SANGRIA << left << setw(6) << "ID" << setw(5) << "Sim" << setw(11) << "Bytes"
         << setw(10) << "Bloq D+I" << setw(8) << "Creado" << "Ubicacion\n" << right;
    for (const Archivo& a : t.archivos) {
        string bloques = to_string(a.bloquesDatos.size()) + "+" + to_string(a.bloquesIndice.size());
        cout << SANGRIA << left << setw(6) << a.nombre << setw(5) << simboloArchivo(a.id)
             << setw(11) << a.tamBytes << setw(10) << bloques
             << setw(8) << ("t=" + to_string(a.creadoEn)) << right
             << describirUbicacion(a, m) << "\n";
    }
}
