# Tarea 3 – Sistemas Operativos: simulador de asignación de archivos

Simula la gestión de almacenamiento secundario con asignación **contigua**, **enlazada** o **indexada**:
creación periódica de archivos, eliminación, acceso a posiciones lógicas, fragmentación y estadísticas.

## Compilación y ejecución (UNIX: Linux / macOS)

```bash
make              # compila con g++ -std=c++17 y genera ./simulador
./simulador       # pide los parámetros por teclado
make clean        # borra binario y objetos
```

Al iniciar, el programa pide:

| Parámetro | Unidad | Ejemplo |
|---|---|---|
| Tamaño del disco | MB | `1` |
| Tamaño de bloque | KB | `4` |
| Mecanismo | `1`/`contigua`, `2`/`enlazada`, `3`/`indexada` | `2` |
| Tamaño mínimo de archivo | KB | `4` |
| Tamaño máximo de archivo | KB | `40` |

Opciones de línea de comandos (opcionales):

- `-s <semilla>`: fija la semilla aleatoria para repetir exactamente una simulación.
- `-x <velocidad>`: acelera el reloj (por ejemplo, `-x 10`, donde 1 s simulado equivale a 0,1 s real). Por defecto corre en tiempo real.
- `-h`: muestra la ayuda.

También se puede alimentar la entrada con un pipe:

```bash
printf '1\n4\n3\n4\n40\n' | ./simulador -s 42
```

`Ctrl+C` termina la simulación antes de tiempo y muestra igualmente las estadísticas finales.

## Funcionamiento

La simulación avanza en ticks de 1 segundo:

- **Cada 2 s** (t = 0, 2, 4, …) se crea un archivo de tamaño aleatorio en `[mín, máx]` KB, con resolución en bytes.
- **Desde t = 30 s, cada 5 s**, se elimina un archivo al azar (se liberan sus bloques) y se accede a una posición lógica (byte) aleatoria de otro archivo al azar. Se muestran el bloque lógico, el bloque físico, el recorrido y la cantidad de accesos a disco.
- Si en un mismo segundo coinciden eventos, el orden es **eliminar → acceder → crear**.
- Después de cada evento se dibuja el mapa del disco (`.` libre, `*` índice, letra = archivo) con la fragmentación externa. Cada 10 s se muestra la tabla de archivos con sus bloques.
- La simulación termina cuando un archivo nuevo no cabe: no hay bloques libres suficientes o, en la asignación contigua, ningún hueco es lo bastante grande (fragmentación externa). Al terminar se muestran las estadísticas finales.

### Decisiones de diseño

- 1 MB = 1024 KB y 1 KB = 1024 B. Si el disco no es múltiplo del bloque, el sobrante no se usa.
- Un puntero o dirección de bloque ocupa **4 bytes**.
- **Contigua**: estrategia *first-fit*, sin compactación. Acceso directo con **1 lectura**: físico = inicio + bloque lógico.
- **Enlazada**: cada bloque guarda 4 B de puntero al siguiente, así que cada bloque tiene `B − 4` bytes útiles. Se usan los primeros bloques libres del disco. Llegar al bloque lógico *n* requiere **n + 1 lecturas**, siguiendo los punteros almacenados en el disco.
- **Indexada**: un bloque índice tiene `B / 4` punteros. Si el archivo necesita más, se **encadenan bloques índice**: cada uno usa `B/4 − 1` entradas y la última apunta al siguiente índice. Llegar a un bloque requiere **k + 2 lecturas**, donde k es el número de índices que hay que saltar; normalmente son 2.
- La lectura de la entrada de directorio no se cuenta como acceso.
- **Fragmentación externa** = `1 − mayor_hueco / bloques_libres`. Solo afecta a la asignación contigua. En enlazada e indexada es 0 por definición, porque cualquier bloque libre sirve, aunque igual se informan los huecos.
- Además se informan la fragmentación interna (bytes sin usar en el último bloque de cada archivo) y el overhead de punteros e índices.

### Estadísticas finales

Se muestran:
- Motivo de término y tiempo simulado.
- Utilización del disco (bloques de datos y de índice, eficiencia).
- Archivos creados, eliminados y en disco.
- Fragmentación externa (final, promedio y máxima) e interna.
- Promedio de accesos de los accesos simulados y promedio sobre todos los bloques de los archivos en disco.

## Estructura del código

Hay un módulo por funcionalidad. El `.h` expone las funciones y estructuras del módulo y el `.cpp` las implementa.
`common.h` contiene los includes, `using namespace std;` y los tipos compartidos.

| Archivo | Responsabilidad |
|---|---|
| `src/main.cpp` | Punto de entrada |
| `src/common.h` | Includes, constantes (`TAM_PUNTERO`), `Mecanismo`, `ResultadoAcceso` |
| `src/config.*` | Lectura y validación de parámetros (stdin y opciones) |
| `src/disco.*` | Bloques del disco: libres/ocupados, dueño, punteros, huecos |
| `src/archivos.*` | Estructura `Archivo` y tabla de archivos (directorio) |
| `src/contigua.*` | Asignación y acceso contiguo (first-fit) |
| `src/enlazada.*` | Asignación y acceso enlazado |
| `src/indexada.*` | Asignación y acceso indexado (índices encadenados) |
| `src/asignacion.*` | Delega en el mecanismo elegido |
| `src/fragmentacion.*` | Fragmentación externa e interna |
| `src/estadisticas.*` | Contadores y reporte final |
| `src/pantalla.*` | Mapa del disco, tabla de archivos y formatos |
| `src/simulador.*` | Reloj de la simulación y eventos crear / eliminar / acceder |

## Requisitos del enunciado y dónde se ven

| Requisito | Dónde se cumple |
|---|---|
| Entrada de disco (MB), bloque (KB), mecanismo y rango de tamaños | `config.cpp`: se piden por teclado y se validan |
| Disco dividido en bloques con registro de libres y ocupados | `disco.*`: dueño, tipo y puntero de cada bloque; mapa en pantalla |
| Crear un archivo cada 2 s con tamaño aleatorio | `simulador.cpp`, `eventoCrear` |
| Espacio de punteros y bloques índice | Enlazada: 4 B por bloque. Indexada: bloques índice, encadenados si hace falta |
| Seguimiento de los bloques de cada archivo | Tabla de archivos (cada 10 s y al final) y ubicación al crear |
| Desde t=30, eliminar un archivo cada 5 s | `eventoEliminar`: muestra los bloques liberados |
| Desde t=30, acceder a una posición lógica cada 5 s | `eventoAcceder`: posición, bloque lógico, bloque físico, recorrido y accesos |
| Registro de la fragmentación externa | Se calcula después de cada evento (final, promedio y máxima) |
| Fin por falta de espacio o por fragmentación externa (contigua) | `asignar*` devuelve `SIN_ESPACIO` o `FRAGMENTACION_EXTERNA` |
| Estadísticas finales | `estadisticas.cpp` |

## Demostración

Con semilla fija, cada ejecución se repite exactamente igual en la misma plataforma y biblioteca estándar (los resultados de la tabla corresponden a Ubuntu Linux con `g++` / `libstdc++`). El tiempo indicado es el simulado; con `-x 5` dura cinco veces menos.

```bash
printf '1\n4\n1\n4\n40\n' | ./simulador -s 42 -x 5    # contigua
printf '1\n4\n2\n4\n40\n' | ./simulador -s 42 -x 5    # enlazada
printf '1\n4\n3\n4\n40\n' | ./simulador -s 42 -x 5    # indexada
printf '16\n1\n3\n300\n900\n' | ./simulador -s 7 -x 20  # indexada con índices encadenados
```

Resultados esperados (disco de 1 MB, bloques de 4 KB, archivos de 4 a 40 KB):

| Mecanismo | Fin | Motivo | Creados / eliminados | Uso del disco | Frag. externa final | Accesos promedio | Overhead |
|---|---|---|---|---|---|---|---|
| Contigua | t=124 s | Fragmentación externa: 16 bloques libres, pero el mayor hueco es de 8 y se necesitan 9 | 62 / 19 | 93,75 % | 50,00 % | 1,00 | 0 B |
| Enlazada | t=128 s | Sin espacio: quedan 4 bloques libres y se necesitan 9 | 64 / 20 | 98,44 % | 0 % | 3,05 (4,00 sobre todos los bloques) | 1008 B |
| Indexada | t=114 s | Sin espacio: queda 1 bloque libre y se necesitan 8 | 57 / 17 | 99,61 % | 0 % | 2,00 | 160 KB (40 índices) |

En el caso de índices encadenados (bloques de 1 KB, es decir, 256 punteros por índice), el acceso de t=50 al bloque lógico 259 del archivo F1 cae en el segundo índice. Se leen los índices 0 y 1 y luego el bloque de datos 261: **3 accesos**. La simulación termina en t=72 s por falta de espacio (78 bloques índice, promedio de 2,33 accesos simulados y 2,75 sobre todos los bloques). Como el disco tiene más de 1024 bloques, el mapa no se dibuja y solo se muestra el resumen.

### Ejemplo de salida (indexada)

```
[t=  30s] ELIMINAR F6 [F] -> libera 10 bloques: 40, 41, 42, 43, 44, 45, 46, 47, 48, 49
[t=  30s] ACCESO   F10 [J] (20531 B) posición lógica 2933 B
           bloque lógico 0, desplazamiento 2933 B -> bloque físico 71
           accesos a disco: 2 | recorrido: 70 -> 71
[t=  30s] CREAR    F16 [P] 30199 B (29.49 KB) -> 8 bloques de datos + 1 índice
           índice: 40 | datos: 41,42,43,44,45,46,47,48
               0 |*AAAAA*BBBBBBBBB*CCCCCCCCCC*DDD*EEEEEEEE*PPPPPPPP.*GGGGGGG*HHHHH|
              64 |HH*III*JJJJJJ*KKK*LL*MM*NNNNNN*OOOOOOOOO........................|
```

## Comparación de los mecanismos

- **Contigua:** acceso directo en 1 lectura y sin overhead, pero la fragmentación externa la obliga a terminar aunque quede espacio libre.
- **Enlazada:** aprovecha casi todo el disco y no tiene fragmentación externa, pero el acceso es secuencial: el costo crece con la posición dentro del archivo.
- **Indexada:** acceso directo (2 lecturas con un índice) sin necesitar contigüidad, a cambio de al menos un bloque completo de índice por archivo.