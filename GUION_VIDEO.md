# Guion del video: Tarea 3, Sistemas Operativos

**Duración objetivo:** 11:45 (el máximo es 12:00).
**Formato:** cada sección indica el tiempo, lo que se muestra en pantalla (**PANTALLA**) y el texto que se lee (**DECIR**).

## Preparación (antes de grabar)

- Terminal con fuente grande y ventana de al menos 90 columnas, para que el mapa del disco no se corte.
- Editor abierto con estas pestañas, en este orden: `README.md`, `disco.h`, `contigua.cpp`, `enlazada.cpp`, `indexada.cpp`, `fragmentacion.cpp`, `simulador.cpp`, `estadisticas.cpp`.
- Ejecutar `make clean` antes de empezar.
- Todas las ejecuciones usan semilla fija (`-s 42` o `-s 7`), así que los resultados que aparecen en este guion son exactamente los que se verán en pantalla.
- Ensayar una vez completo con cronómetro. Si sobra tiempo, alargar la sección 8 (código); si falta, usar `-x 10` en las secciones 5 y 6.

---

## 1. Introducción (0:00 – 0:50)

**PANTALLA:** `README.md` abierto en el editor.

**DECIR:**
> Hola, en este video presentamos la Tarea 3 de Sistemas Operativos. Hicimos un simulador en C++ de la gestión de almacenamiento secundario, con las tres técnicas de asignación de archivos vistas en clase: contigua, enlazada e indexada.
>
> El programa divide un disco lógico en bloques y lleva el registro de cuáles están libres y cuáles ocupados. Cada dos segundos crea un archivo de tamaño aleatorio. A partir del segundo treinta, cada cinco segundos, elimina un archivo al azar y accede a una posición lógica de otro archivo, mostrando en qué bloque físico está y cuántos accesos a disco se necesitaron para llegar. La simulación termina cuando un archivo nuevo no cabe, ya sea por falta de espacio o por fragmentación externa, y entonces muestra las estadísticas finales.
>
> Primero muestro cómo se compila, después una ejecución de cada mecanismo y al final explico las partes principales del código.

---

## 2. Compilación en UNIX (0:50 – 1:20)

**PANTALLA:** terminal.

```bash
make clean && make
```

**DECIR:**
> El proyecto se compila con un Makefile usando g++ con el estándar C++17. Tenemos activadas las opciones `-Wall` y `-Wextra`, y compila sin ninguna advertencia. El resultado es un ejecutable llamado `simulador`. Lo probamos en macOS y funciona igual en Linux.

---

## 3. Entrada de parámetros y validación (1:20 – 2:30)

**PANTALLA:** ejecutar a mano e ingresar valores incorrectos a propósito.

```bash
./simulador
```

| Pregunta | Escribir | Qué pasa |
|---|---|---|
| Tamaño del disco (MB) | `abc`, luego `0`, luego `1` | Rechaza los dos primeros |
| Tamaño de bloque (KB) | `0`, luego `4` | Rechaza el 0 |
| Mecanismo | `foo`, luego `contigua` | Rechaza `foo` |
| Tamaño mínimo (KB) | `10` | Lo acepta |
| Tamaño máximo (KB) | `5`, luego `40` | Rechaza un máximo menor que el mínimo |

**DECIR (mientras se escribe):**
> Como pide el enunciado, los parámetros se ingresan por input: el tamaño del disco en megabytes, el tamaño de bloque en kilobytes, el mecanismo de asignación y el rango de tamaños de los archivos.
>
> Todas las entradas se validan. Si escribo texto o un cero, el programa lo rechaza y vuelve a preguntar. Tampoco acepta un bloque más grande que el disco. El mecanismo se puede elegir con el número o escribiendo el nombre. Si el máximo es menor que el mínimo, también lo rechaza.

**PANTALLA:** el resumen de parámetros que imprime el programa.

**DECIR:**
> Antes de empezar, el programa muestra un resumen: un disco de 1 MB con bloques de 4 KB queda dividido en 256 bloques. También muestra el tamaño de los punteros, que fijamos en 4 bytes, y la semilla aleatoria, que permite repetir exactamente una misma simulación.

**PANTALLA:** dejar que se creen dos o tres archivos y presionar **Ctrl+C**.

**DECIR:**
> Si apretamos Ctrl+C, la simulación se detiene, pero igual muestra las estadísticas finales.

---

## 4. Asignación contigua (2:30 – 5:00)

### 4a. En tiempo real hasta t=35 (2:30 – 3:55)

**PANTALLA:**

```bash
printf '1\n4\n1\n4\n40\n' | ./simulador -s 42
```

**DECIR (al partir):**
> Ahora la asignación contigua, en tiempo real. Pasamos los parámetros con un pipe: disco de 1 MB, bloques de 4 KB, archivos entre 4 y 40 KB.

**DECIR (en t=0, cuando aparece F1):**
> En el segundo cero se crea el primer archivo, F1, de 19.891 bytes. Necesita 5 bloques, así que ocupa del bloque 0 al 4. En contigua el directorio solo necesita guardar el bloque de inicio y el largo.

**DECIR (sobre el mapa):**
> Este es el mapa del disco: cada letra es un bloque de datos de un archivo y cada punto es un bloque libre. Debajo aparecen los bloques libres, la cantidad de huecos, el hueco más grande y la fragmentación externa.

**DECIR (t=2 a t=10):**
> Cada dos segundos se crea un archivo nuevo de tamaño aleatorio dentro del rango. Con first-fit, cada archivo se ubica en el primer hueco donde cabe completo.

**DECIR (t=10, aparece la tabla):**
> Cada diez segundos se imprime la tabla de archivos: el nombre, la letra del mapa, el tamaño, la cantidad de bloques, el segundo en que se creó y dónde quedó en el disco. Así se ve en todo momento qué bloques tiene cada archivo.

**DECIR (t=30, el momento clave; hacer una pausa aquí):**
> Llegamos al segundo treinta, y desde aquí empiezan los eventos periódicos. Primero se elimina un archivo al azar: F12, que libera los bloques 41 al 46.
>
> Después se accede a una posición lógica de un archivo al azar: el byte 474 de F9. Ese byte está en el bloque lógico 0, con un desplazamiento de 474 bytes, y corresponde al bloque físico 34. En contigua siempre basta **un acceso**, porque el bloque físico se calcula directo como inicio más bloque lógico.
>
> Por último se crea F16, de 8 bloques. Fíjense que no cupo en el hueco de 6 bloques que dejó F12, así que first-fit lo puso más adelante, en el bloque 65. Ese hueco de 6 bloques es justamente el origen de la fragmentación externa.

**DECIR (t=35):**
> Esto se repite cada cinco segundos: eliminar, acceder y crear. Con el tiempo, el mapa se va llenando de huecos.

**PANTALLA:** Ctrl+C.

### 4b. Acelerado hasta el final (3:55 – 5:00)

**PANTALLA:**

```bash
printf '1\n4\n1\n4\n40\n' | ./simulador -s 42 -x 5
```

**DECIR (mientras corre, unos 26 segundos):**
> Para no esperar dos minutos, repetimos la misma simulación con la opción `-x 5`, que acelera el reloj cinco veces. Como la semilla es la misma, la simulación es idéntica. Se nota cómo el disco se llena y aparecen más huecos pequeños entre los archivos.

**DECIR (al terminar en t=132):**
> La simulación terminó en el segundo 132 por **fragmentación externa**. El archivo F67 necesita 7 bloques contiguos y en el disco quedan 13 bloques libres, pero el hueco más grande tiene solo 5. Hay espacio suficiente, pero no está junto, y en contigua eso impide la asignación. Es exactamente el caso que pide el enunciado.

**PANTALLA:** subir hasta las estadísticas.

**DECIR:**
> En las estadísticas finales se ve que el disco quedó al 94,92 % de uso. Se crearon 66 archivos y se eliminaron 21. La fragmentación externa final es de 61,54 %: la calculamos como uno menos el hueco más grande dividido por los bloques libres, y también se informan su promedio y su máximo. Todos los accesos costaron 1 lectura, así que el promedio es 1. Además mostramos la fragmentación interna, que es el espacio perdido en el último bloque de cada archivo.

---

## 5. Asignación enlazada (5:00 – 6:35)

**PANTALLA:**

```bash
printf '1\n4\n2\n4\n40\n' | ./simulador -s 42 -x 5
```

**DECIR (al partir, sobre los parámetros):**
> Ahora la asignación enlazada. Aquí cada bloque reserva 4 bytes para el puntero al siguiente bloque, así que cada bloque guarda 4.092 bytes útiles en vez de 4.096. Lo consideramos al calcular cuántos bloques necesita cada archivo.

**DECIR (al crear archivos):**
> La ubicación de cada archivo se muestra como una cadena: bloque inicial, bloque final y la secuencia de punteros. El puntero se guarda en el propio bloque del disco simulado.

**DECIR (en t=80, cuando se crea F41; si pasa rápido, se puede buscar subiendo después):**
> Por ejemplo, F41 quedó en la cadena 62, 63, 64 y 128: no necesita bloques contiguos, porque usa cualquier bloque libre y los une con punteros. Por eso aquí no hay fragmentación externa.

**DECIR (sobre el acceso de t=80):**
> En el acceso de este mismo segundo se pide el byte 21.243 de F37, que cae en el bloque lógico 5. Para llegar hay que partir del primer bloque y seguir los punteros uno por uno: 146, 147, 148, 149, 150 y 151. Son **6 accesos**. En general, llegar al bloque lógico n cuesta n más 1 lecturas, porque el acceso es secuencial.

**DECIR (al terminar en t=138):**
> Esta vez la simulación termina en el segundo 138, pero por **falta de espacio**: el archivo F70 necesita 9 bloques y queda solo 1 libre. El disco llegó al 99,61 % de uso, bastante más que con contigua, y la fragmentación externa es 0 % porque cualquier bloque libre sirve.
>
> El overhead de punteros es de 1.020 bytes, 4 por cada bloque. El costo está en los accesos: 2 en promedio en los accesos simulados y 3,71 si se calcula sobre todos los bloques de los archivos que quedaron en disco.

---

## 6. Asignación indexada (6:35 – 7:50)

**PANTALLA:**

```bash
printf '1\n4\n3\n4\n40\n' | ./simulador -s 42 -x 5
```

**DECIR (al partir):**
> Por último, la asignación indexada. Cada archivo tiene un bloque índice con los punteros a todos sus bloques de datos. En el mapa, el índice aparece con un asterisco. Con bloques de 4 KB y punteros de 4 bytes, un índice guarda 1.024 punteros.

**DECIR (en t=0):**
> F1 tiene 5 bloques de datos y además un bloque índice: el índice es el bloque 0 y los datos van del 1 al 5. El bloque índice se descuenta del espacio del disco igual que uno de datos.

**DECIR (en el acceso de t=30):**
> En el segundo treinta se accede al byte 474 de F9. Primero se lee su bloque índice, el 42, y con el puntero que guarda se llega al bloque de datos 43. Son **2 accesos**, sin importar en qué parte del archivo esté el byte: es acceso directo, como en contigua, pero sin necesitar bloques contiguos.

**DECIR (al terminar en t=118):**
> Termina en el segundo 118 por falta de espacio. Se ve el costo de este mecanismo: 41 de los 254 bloques ocupados son índices, es decir, 164 KB de overhead. Por eso solo el 75 % del espacio ocupado tiene datos reales. A cambio, todos los accesos costaron 2 lecturas.

---

## 7. Caso borde: índices encadenados (7:50 – 8:50)

**PANTALLA:**

```bash
printf '16\n1\n3\n300\n900\n' | ./simulador -s 7 -x 20
```

**DECIR (al partir):**
> Falta un caso: ¿qué pasa si un archivo necesita más punteros de los que caben en un bloque índice? Para probarlo usamos un disco de 16 MB con bloques de 1 KB, donde un índice tiene 256 punteros, y archivos de entre 300 y 900 KB, que necesitan cientos de bloques.
>
> En ese caso **encadenamos bloques índice**: cada índice usa 255 entradas para datos y la última apunta al índice siguiente. Al crear los archivos se ve que usan 2, 3 o 4 índices. Como este disco tiene más de mil bloques, el mapa no se dibuja; solo se muestra el resumen.

**DECIR (en el acceso de t=50; dejar que llegue y presionar Ctrl+C):**
> En el segundo cincuenta se accede al byte 567.696 de F3, que está en el bloque lógico 554. Como cada índice cubre 255 bloques, ese bloque está en el tercer índice. Hay que leer el primer índice, el 1365, saltar al 1366 y luego al 1367, y recién ahí leer el bloque de datos 1923. Son **4 accesos**: el número de índices que hay que saltar más dos.

---

## 8. Explicación del código (8:50 – 11:00)

**PANTALLA:** recorrer las pestañas del editor, mostrando solo la función indicada (unos 15 a 20 segundos cada una).

**`disco.h`**: struct `Disco`
> El disco se representa con tres arreglos, con una posición por bloque: el archivo dueño, el tipo de bloque (libre, datos o índice) y el puntero guardado en él. Así se mantiene el registro de bloques libres y ocupados, y también los punteros de la asignación enlazada y de la cadena de índices.

**`contigua.cpp`**: `buscarHuecoFirstFit` y `asignarContigua`
> En contigua recorremos el disco buscando el primer hueco con suficientes bloques seguidos; eso es first-fit. Primero revisamos si alcanzan los bloques libres en total: si no alcanzan, el resultado es "sin espacio". Si alcanzan pero no hay un hueco suficiente, el resultado es "fragmentación externa". Así distinguimos los dos motivos de término.

**`enlazada.cpp`**: `asignarEnlazada` y `accederEnlazada`
> En enlazada tomamos bloques libres cualesquiera y en cada uno escribimos el puntero al siguiente. Para acceder no usamos la lista del archivo: partimos del bloque inicial y seguimos los punteros guardados en el disco, contando cada lectura.

**`indexada.cpp`**: `bloquesIndiceIndexada` y `accederIndexada`
> En indexada calculamos cuántos bloques índice hacen falta: uno si caben todos los punteros y, si no, se encadenan. Para acceder dividimos el bloque lógico por la capacidad de un índice; eso indica cuántos índices hay que saltar y en qué posición está el puntero.

**`fragmentacion.cpp`**: `calcularFragmentacion`
> La fragmentación externa se calcula como uno menos el hueco más grande dividido por los bloques libres: mide qué parte del espacio libre no sirve para un archivo grande. Solo afecta a contigua. En enlazada e indexada vale cero, aunque igual informamos los huecos. Se registra después de cada evento para obtener el promedio y el máximo.

**`simulador.cpp`**: bucle de `ejecutarSimulacion`
> El ciclo principal avanza un segundo por iteración. Cada dos segundos crea un archivo. Desde el segundo treinta, cada cinco, elimina un archivo y accede a otro. Si los eventos coinciden en el mismo segundo, el orden es eliminar, acceder y crear. Si la creación falla, el ciclo termina. La opción `-x` solo cambia cuánto se duerme entre iteraciones, no la lógica.

**`estadisticas.cpp`**: `mostrarEstadisticasFinales`
> Al terminar se muestran la utilización del disco, los archivos creados, eliminados y en disco, la fragmentación externa final, promedio y máxima, y dos promedios de accesos: el de los accesos simulados y el de todos los bloques de los archivos que quedaron en disco.

---

## 9. Cierre (11:00 – 11:45)

**PANTALLA:** la tabla de resultados del `README.md`, sección "Demostración".

**DECIR:**
> Para cerrar, comparemos los tres mecanismos con la misma semilla.
>
> La **contigua** tiene el acceso más rápido, siempre una lectura, y no gasta espacio en punteros. Pero fue la primera en terminar, por fragmentación externa, con espacio libre que no se podía usar.
>
> La **enlazada** aprovechó casi todo el disco y no tiene fragmentación externa. A cambio, el acceso es secuencial y se vuelve más caro mientras más adentro del archivo esté el dato.
>
> La **indexada** combina acceso directo, siempre dos lecturas, con no necesitar contigüidad. El costo es al menos un bloque índice completo por archivo.
>
> Es el compromiso entre espacio, velocidad de acceso y fragmentación que estudiamos en el curso. Muchas gracias.

---

## Puntos que no pueden faltar

Si hay que recortar, se recorta la sección 8 y nunca estos momentos:

1. El evento del segundo 30 en tiempo real (sección 4a): demuestra los tiempos de 2 s, 30 s y 5 s del enunciado.
2. El término por fragmentación externa en contigua (sección 4b).
3. El término por falta de espacio (secciones 5 y 6).
4. Un acceso con varios saltos en enlazada (6 accesos) y en índices encadenados (4 accesos).
5. Las estadísticas finales.
