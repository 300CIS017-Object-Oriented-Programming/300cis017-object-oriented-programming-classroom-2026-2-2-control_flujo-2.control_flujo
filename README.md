# Sesión 2: Archivos separados, parámetros y condicionales
**Menú de consola de Sonora**

---
En la Sesión 1 todo tu código vivía en un único `main.cpp`. Funcionaba
porque el programa era pequeño, con unas cuantas variables, un par de
cálculos y unos `std::cout`. Hoy construyes algo con más piezas: un
catálogo de canciones, funciones que clasifican canciones, funciones
que recomiendan canciones, y un menú que el usuario navega. Meter todo
eso en un solo archivo empieza a ser difícil de mantener, porque cada
función nueva se suma al mismo bloque de código sin ninguna
organización entre ellas.

Esta sesión reparte ese código en archivos independientes, decide cómo
cada función recibe sus parámetros, y usa condicionales para que el
menú de Sonora tome decisiones distintas según los datos de cada
canción.
## Tabla de contenido

1. [Por qué separar en archivos .h y .cpp](#1-por-qué-separar-en-archivos-h-y-cpp)
2. [El menú de consola en main.cpp](#2-el-menú-de-consola-en-maincpp)
3. [Variables locales](#3-variables-locales)
4. [Paso de parámetros: por valor y por referencia](#4-paso-de-parámetros-por-valor-y-por-referencia)
5. [Condicionales simples, anidados y encadenados](#5-condicionales-simples-anidados-y-encadenados)
6. [Operadores booleanos](#6-operadores-booleanos)
7. [switch](#7-switch)
8. [Cierra el menú de Sonora](#8-cierra-el-menú-de-sonora)

---

Abre el Codespace del curso igual que en la Sesión 1. El mismo
`devcontainer.json` que instaló el compilador la sesión pasada sigue
ahí. No necesitas configurar nada de nuevo: el ambiente ya tiene `g++`
disponible apenas termina de cargar.

En el explorador de archivos, a la izquierda de la pantalla, vas a
encontrar tres archivos nuevos dentro de `src/`: `main.cpp`,
`reproductor.h` y `reproductor.cpp`. Los tres archivos existen para que
el catálogo de canciones de Sonora y sus operaciones vivan repartidos
en piezas pequeñas, en vez de un solo archivo enorme. El diagrama de
abajo muestra cómo se relacionan.

![Relación entre reproductor.h, reproductor.cpp, main.cpp y la compilación](img/hcpp_main_relacion.svg)

## 1. Por qué separar en archivos .h y .cpp

Abre `src/main.cpp`. Junto a él vas a encontrar
`reproductor.h` y `reproductor.cpp`.

Si `mostrar_cancion`, `registrar_reproduccion` y las demás funciones de
hoy vivieran dentro de `main.cpp`, ese archivo crecería con cada sesión
nueva: arreglos en la Sesión 3, matrices en la Sesión 4, structs más
grandes en la Sesión 5. Para la Sesión 6 tendrías que revisar cientos
de líneas solo para encontrar una función. Separar el código por
responsabilidad evita ese crecimiento.

🎓 **¿Sabías qué?** Repartir el código según lo que hace cada parte
tiene un nombre en ingeniería de software: *separación de
responsabilidades* (en inglés, *separation of concerns*). La idea
surgió porque los programas crecían y se volvían difíciles de mantener
cuando todo el código compartía un mismo archivo. Darle a cada archivo
una responsabilidad clara hace que un cambio en una parte afecte menos
a las demás, y que el programa se entienda y se corrija con más
facilidad.

### Compilar un programa repartido en varios archivos

En la Sesión 1 compilabas un solo archivo con `g++ src/main.cpp -o
sonora`. Ahora que el código vive en tres archivos, el compilador
necesita saber cuáles tiene que traducir. Debes listar cada archivo
`.cpp` que participa en el programa, separado por espacios, pero nunca
un `.h`.

```bash
g++ src/main.cpp src/reproductor.cpp -o sonora
./sonora
```

`reproductor.h` no aparece en ese comando porque un `.h` no se
compila por su cuenta. Cada archivo que lo necesita lo trae con
`#include "reproductor.h"`, y ese `#include` es lo que le entrega al
compilador el contenido del encabezado en el momento de traducir
`main.cpp` o `reproductor.cpp`. Si olvidas listar `reproductor.cpp` en
el comando, el compilador ve que `main.cpp` llama a `mostrar_cancion`
pero no encuentra su implementación en ningún lado, y el enlazador
falla con un error de símbolo no definido.

**El archivo `.h` (encabezado) declara qué existe.** Contiene el
struct `Cancion` y los prototipos de las funciones, con su nombre, sus
parámetros y qué retornan, sin una sola línea de implementación. Ese
nombre, esos parámetros y ese tipo de retorno, sin el cuerpo entre
llaves, es lo que se llama un **prototipo**. Le basta al compilador
para saber que la función existe y cómo se llama, aunque todavía no
sepa cómo funciona por dentro.

`Cancion` es una caja que agrupa varios datos relacionados bajo un solo
nombre, y accedes a cada campo con un punto, `cancion.titulo`. Ya viene
armada en `reproductor.h`, no tienes que construirla tú. Vas a estudiar
a fondo qué es un **struct** y cómo se define uno más adelante, por
ahora te basta con usarla.

**El archivo `.cpp` implementa cómo funciona** cada una de esas
declaraciones. **Y `main.cpp` solo orquesta.** Llama las funciones que
ya existen en otro lado, en el orden que el menú necesita, sin calcular
nada por sí mismo.

Es la misma separación que ya conoces de la parte de Python.
`main.py` tampoco calcula nada directamente, solo coordina llamadas a
funciones que viven en otros módulos. `main.cpp` cumple aquí ese mismo
papel de director de orquesta.

| Archivo | Contiene | No contiene |
|---|---|---|
| `reproductor.h` | El struct `Cancion`, los prototipos de las funciones y su comentario Doxygen | El cuerpo de ninguna función |
| `reproductor.cpp` | La implementación completa de cada función declarada en `reproductor.h` | Llamadas al menú ni lógica de otras partes del programa |
| `main.cpp` | El menú y las llamadas a las funciones que ya existen en `reproductor.h`/`.cpp` | Cálculos o lógica de negocio propia |

Cada función declarada en `reproductor.h` trae, justo encima de su
prototipo, un comentario entre `/**` y `*/` que describe qué hace la
función. Ese formato se llama comentario **Doxygen**, y las líneas que
empiezan con `@param` documentan cada parámetro, mientras que `@return`
documenta lo que la función retorna. Vas a escribir ese mismo formato
en cada función nueva que declares.

Abre `reproductor.h`:

```cpp
// src/reproductor.h
#pragma once

#include <string>
#include <vector>

struct Cancion {
    std::string titulo;
    std::string artista;
    std::string genero;
    int duracion_segundos;
    int reproducciones;
    double calificacion;
};

/**
 * Imprime los datos principales de una cancion en una sola linea.
 *
 * @param cancion Cancion a mostrar.
 */
void mostrar_cancion(Cancion& cancion);

/**
 * Suma una reproduccion al contador de la cancion recibida.
 *
 * @param cancion Cancion cuyo contador de reproducciones se incrementa.
 */
void registrar_reproduccion(Cancion& cancion);
```

Fíjate en el `&` después de `Cancion` en los dos prototipos. Todavía no
has estudiado qué hace ahí, así que por ahora cópialo tal como aparece
en el ejemplo. La sección 4 de hoy, Paso de parámetros, explica
exactamente qué significa y por qué está ahí.

🎓 **¿Sabías qué?** La convención de nombres de este curso, `snake_case`
para funciones y variables, `PascalCase` para structs y clases, está
inspirada en el *Google C++ Style Guide*, la guía de estilo que usan
proyectos como Chromium y buena parte del código interno de Google,
adaptada aquí para que funciones y variables compartan una sola
convención. El lenguaje C++ no obliga a ninguna convención de nombres
en particular; un equipo la adopta para que el código de distintas
personas se lea de forma consistente.

`#pragma once` es una guarda de inclusión. Le dice al compilador que,
si este archivo se termina incluyendo dos veces en la misma unidad de
compilación, lo procese una sola vez. Sin esa línea, un struct incluido
dos veces produce un error de redefinición, aunque tú solo hayas
escrito `#include` una vez en tu propio código. Otro `.h` que tú mismo
incluyas puede estar incluyendo `reproductor.h` por su cuenta, y ahí
aparece el problema.

🎓 **¿Sabías qué?** Antes de que los compiladores soportaran `#pragma
once`, la misma guarda se escribía a mano con `#ifndef NOMBRE_H`,
`#define NOMBRE_H` justo debajo, y `#endif` al final del archivo.
`#define` crea una constante de preprocesador que existe desde la
primera vez que el archivo se incluye. La segunda vez que el
preprocesador llega al mismo `#ifndef`, esa constante ya existe, y por
eso salta todo el contenido de en medio sin volver a procesarlo.
`#pragma once` hace lo mismo en una sola línea, y es lo que vas a usar
en este curso.

Compruébalo sobre los archivos reales del proyecto, con un experimento
temporal que deshaces apenas termines. Abre `src/reproductor.h` y
comenta su primera línea, `#pragma once`, agregando `//` al inicio.
Crea un archivo nuevo, `src/extra.h`, con una sola línea:

```cpp
#include "reproductor.h"
```

Ahora edita `src/main.cpp` y agrega, justo debajo de
`#include "reproductor.h"`, una línea más:

```cpp
#include "reproductor.h"
#include "extra.h"
```

Compílalo con `g++ src/main.cpp src/reproductor.cpp -o sonora`. El
mensaje es:

```
In file included from src/extra.h:1,
                 from src/main.cpp:3:
src/reproductor.h:8:8: error: redefinition of ‘struct Cancion’
    8 | struct Cancion {
      |        ^~~~~~~
In file included from src/main.cpp:2:
src/reproductor.h:8:8: note: previous definition of ‘struct Cancion’
    8 | struct Cancion {
      |        ^~~~~~~
```

`main.cpp` solo escribió dos `#include`, ninguno repetido, y aun así
el struct llegó dos veces al mismo archivo compilado: una vez de forma
directa y otra a través de `extra.h`. Quita el `//` que comentaba
`#pragma once` en `reproductor.h` y compila otra vez: el error
desaparece sin que hayas tocado `extra.h` ni `main.cpp`. Cuando
termines el experimento, borra el `#include "extra.h"` de `main.cpp` y
el archivo `src/extra.h`; ninguno de los dos pertenece al proyecto de
Sonora.

**El `.cpp` incluye su propio `.h` con comillas, no con ángulos.** Los
ángulos, símbolos de mayor y menor (`<iostream>`) son para bibliotecas del sistema; las comillas
(`"reproductor.h"`) son para archivos del proyecto, y le dicen al
compilador que busque primero en la carpeta actual.

```cpp
// src/reproductor.cpp
#include "reproductor.h"

#include <iostream>

void mostrar_cancion(Cancion& cancion) {
    std::cout << cancion.titulo << " - " << cancion.artista << "\n";
}
```

¿Qué pasa si `main.cpp` usa `Cancion` sin incluir `reproductor.h` en
absoluto? El compilador nunca ve esa declaración y considera que no fue
declarada. Este es otro ejemplo aislado, con su propio `main()` de
prueba, no el `main.cpp` real de Sonora:

```cpp
#include <iostream>

int main() {
    Cancion cancion;
    cancion.titulo = "Prueba";
    std::cout << cancion.titulo << "\n";
    return 0;
}
```

```
main.cpp: In function ‘int main()’:
main.cpp:4:5: error: ‘Cancion’ was not declared in this scope; did you mean ‘union’?
    4 |     Cancion cancion;
      |     ^~~~~~~
      |     union
main.cpp:5:5: error: ‘cancion’ was not declared in this scope; did you mean ‘union’?
    5 |     cancion.titulo = "Prueba";
      |     ^~~~~~~
      |     union
```

El segundo error es una consecuencia del primero. Como `Cancion` no
existe para el compilador, la variable `cancion` tampoco llega a
declararse, y todo lo que dependía de ella cae en cascada.

⚠️ **Error frecuente:** el compilador procesa cada archivo `.cpp` como
si fuera el único que existe, salvo por lo que traes con `#include`. Si
`reproductor.cpp` implementa `mostrar_cancion` pero `main.cpp` no
incluye `reproductor.h`, el compilador no tiene forma de saber que esa
función existe, aunque el archivo `reproductor.cpp` esté justo al lado
en la misma carpeta.

Si olvidas declarar una función en el `.h` antes de usarla en otro
archivo, el proyecto completo deja de compilar, sin importar en cuántos
otros archivos esté correctamente implementada.

> **Pausa y piensa:** `reproductor.h` declara `mostrar_cancion`, pero
> no la implementa. `reproductor.cpp` la implementa, pero no la
> declara de nuevo. ¿Por qué `main.cpp` solo necesita incluir el `.h`
> y nunca el `.cpp`?

Cada función declarada en `reproductor.h` necesita un comentario que
explique qué hace, sin que quien la usa tenga que abrir
`reproductor.cpp` para entenderla. Ya viste ese comentario arriba de
`mostrar_cancion` cuando abriste `reproductor.h` por primera vez, el formato **Doxygen** es el estándar que vas a usar para documentar funciones:

```cpp
/**
 * Imprime los datos principales de una cancion en una sola linea.
 *
 * @param cancion Cancion a mostrar.
 */
void mostrar_cancion(Cancion& cancion);
```

Los procedimientos `void`, como `mostrar_cancion`, no llevan `@return` en el comentario
porque no retornan nada.

🎓 **¿Sabías qué?** Herramientas como Doxygen leen estos comentarios
directamente del código fuente y generan con ellos un sitio de
documentación navegable, sin que nadie tenga que escribir esa
documentación por fuera del código. Por eso el formato importa tanto:
si el comentario no sigue la estructura exacta que la herramienta
espera, no lo reconoce y esa función queda sin documentar en el sitio
generado.

### Ejercicios

🔧 **Consejo de entorno:** compila con
`g++ src/main.cpp src/reproductor.cpp -o sonora` y ejecuta con
`./sonora`.

#### Inducción al error

Imagina que agregas esta función al final de `reproductor.cpp`, pero
olvidas agregar su prototipo en `reproductor.h`:

```cpp
// En reproductor.cpp, sin declaración en reproductor.h
void mostrar_separador() {
    std::cout << "------------------------------\n";
}
```

Y la llamas desde una versión simplificada e ilustrativa de `main.cpp`,
justo antes del menú, no el contenido real y completo del archivo (ese
lo vas a ver completo en la sección 2):

```cpp
#include "reproductor.h"
#include <iostream>

int main() {
    mostrar_separador();
    std::cout << "Bienvenido a Sonora\n";
    return 0;
}
```

Al compilar con `g++ src/main.cpp src/reproductor.cpp -o sonora`, el
mensaje es:

```
main.cpp: In function ‘int main()’:
main.cpp:5:5: error: ‘mostrar_separador’ was not declared in this scope
    5 |     mostrar_separador();
      |     ^~~~~~~~~~~~~~~~
```

¿Por qué el compilador no encuentra `mostrar_separador` si la
implementación existe, completa y sin errores, en el archivo de al
lado? ¿Qué línea exacta hay que agregar, y en qué archivo, para que
`main.cpp` sepa que esa función existe?

#### Básico

📂 `src/reproductor.h`, `src/reproductor.cpp` y `src/main.cpp`

Declara en `reproductor.h` (con su comentario Doxygen) e implementa en
`reproductor.cpp` un procedimiento `mostrar_separador()`, sin
parámetros y sin retorno, que imprima una línea de guiones. Llámalo una
sola vez al inicio de `main()`, antes de que empiece el ciclo del menú.

Compila con `g++ src/main.cpp src/reproductor.cpp -o sonora` y ejecuta
con `./sonora`.

La salida esperada al arrancar el programa es:

```
------------------------------

=== Sonora ===
1. Mostrar catalogo
...
```

<details>
<summary>🔓 Ver solución</summary>

```cpp
// En reproductor.h:
/**
 * Imprime una linea de separacion visual en la consola.
 */
void mostrar_separador();

// En reproductor.cpp:
void mostrar_separador() {
    std::cout << "------------------------------\n";
}

// En main.cpp, como primera linea dentro de main():
int main() {
    mostrar_separador();
    // ... el resto de main() sigue igual
}
```

</details>

#### Intermedio

📂 `src/reproductor.h` y `src/reproductor.cpp`

Este ejercicio te pide interactuar con `std::vector<Cancion>`, la lista de
canciones que vas a estudiar en otras clases. Los vectores en C++ son similares a las listas de Python. Para saber la cantidad de elementos que tiene un vector se utiliza la operación `.size()` que retorna cuántos elementos tiene un vector.

Declara e implementa `contar_canciones(std::vector<Cancion>& catalogo)`,
que retorna un `int` con el tamaño del catálogo recibido.

```cpp
std::cout << "Catalogo con " << contar_canciones(catalogo) << " canciones\n";
```

Agrega esa línea de prueba dentro de `main()` (de forma temporal, o en
un archivo de prueba aparte). Compila con
`g++ src/main.cpp src/reproductor.cpp -o sonora` y ejecuta con
`./sonora`.

Con el catálogo de tres canciones que ya trae `main.cpp`, la salida
esperada es:

```
Catalogo con 3 canciones
```

###### 🔓 Ver solución

```cpp
// En reproductor.h:
/**
 * Cuenta cuantas canciones tiene el catalogo.
 *
 * @param catalogo Vector con las canciones disponibles.
 * @return Numero de canciones en el catalogo.
 */
int contar_canciones(std::vector<Cancion>& catalogo);

// En reproductor.cpp:
int contar_canciones(std::vector<Cancion>& catalogo) {
    return catalogo.size();
}
```

#### Avanzado

📂 `src/main.cpp`

Conecta las dos funciones anteriores al inicio de `main()`, antes del
ciclo del menú: mostrar un separador y luego un mensaje de bienvenida
con el total de canciones.

```cpp
int main() {
    std::vector<Cancion> catalogo = {
        {"La Gota Fria", "Carlos Vives", "Vallenato", 245, 1250000, 4.6},
        {"La Rebelion", "Joe Arroyo", "Salsa", 260, 82000, 4.2},
        {"Rio", "Bomba Estereo", "Electronica", 210, 15300, 3.8},
    };

    mostrar_separador();
    std::cout << "Catalogo con " << contar_canciones(catalogo) << " canciones\n";

    // ... el ciclo del menu sigue igual
```

Compila con `g++ src/main.cpp src/reproductor.cpp -o sonora` y ejecuta
con `./sonora`.

La salida esperada al arrancar el programa es:

```
------------------------------
Catalogo con 3 canciones

=== Sonora ===
1. Mostrar catalogo
...
```

###### 🔓 Ver solución
```cpp
int main() {
    std::vector<Cancion> catalogo = {
        {"La Gota Fria", "Carlos Vives", "Vallenato", 245, 1250000, 4.6},
        {"La Rebelion", "Joe Arroyo", "Salsa", 260, 82000, 4.2},
        {"Rio", "Bomba Estereo", "Electronica", 210, 15300, 3.8},
    };

    mostrar_separador();
    std::cout << "Catalogo con " << contar_canciones(catalogo) << " canciones\n";

    bool ejecutando = true;
    while (ejecutando) {
        // ... resto del menu sin cambios
    }
}
```


#### Reto

Propón tu propia pareja función más procedimiento para el catálogo de
Sonora, declarada en `reproductor.h` e implementada en
`reproductor.cpp`. Por ejemplo, una función que calcule la duración
total del catálogo en segundos, o un procedimiento que imprima solo el
título de la canción con más reproducciones. Decide tú la firma.

<details>
<summary>🧭 Pistas</summary>

- Si tu función retorna un valor (como un `int` con la duración
  total), no lleva `void`. Si solo imprime algo en la consola, es un
  procedimiento, y su tipo de retorno es `void`.
- Declara el prototipo en `reproductor.h` con su comentario Doxygen
  antes de escribir el cuerpo en `reproductor.cpp`.
- Para sumar o comparar un dato de todas las canciones, recorre el
  catálogo con el mismo ciclo `for (Cancion& cancion : catalogo)` que
  viste en la sección 2.

</details>

Cuando termines tu solución, compílala con
`g++ src/main.cpp src/reproductor.cpp -o sonora` y ejecuta con
`./sonora`.

---

## 2. El menú de consola en main.cpp

Con `reproductor.h` y `reproductor.cpp` en su lugar, `main.cpp` ya
puede dejar de ser un programa de una sola pasada y convertirse en un
menú que el usuario navega mientras quiera. Vas a construir ese menú
poco a poco, sección por sección. Primero revisa el esqueleto
completo.

```cpp
// src/main.cpp
#include "reproductor.h"

#include <iostream>
#include <vector>

int main() {
    std::vector<Cancion> catalogo = {
        {"La Gota Fria", "Carlos Vives", "Vallenato", 245, 1250000, 4.6},
        {"La Rebelion", "Joe Arroyo", "Salsa", 260, 82000, 4.2},
        {"Rio", "Bomba Estereo", "Electronica", 210, 15300, 3.8},
    };

    bool ejecutando = true;
    while (ejecutando) {
        std::cout << "\n=== Sonora ===\n";
        std::cout << "1. Mostrar catalogo\n";
        std::cout << "2. Registrar una reproduccion\n";
        std::cout << "3. Clasificar una cancion por reproducciones\n";
        std::cout << "4. Ver si una cancion es recomendable\n";
        std::cout << "5. Interpretar una calificacion (1 a 5)\n";
        std::cout << "6. Salir\n";
        std::cout << "Elige una opcion: ";

        int opcion = 0;
        std::cin >> opcion;

        switch (opcion) {
            case 1:
                for (Cancion& cancion : catalogo) {
                    mostrar_cancion(cancion);
                }
                break;
            // case 2:
            //     // Se descomenta en la seccion 4 (paso de parametros)
            //     std::cout << "Antes: " << catalogo[0].reproducciones << "\n";
            //     registrar_reproduccion(catalogo[0]);
            //     std::cout << "Despues: " << catalogo[0].reproducciones << "\n";
            //     break;
            // case 3:
            //     // Se descomenta en la seccion 5 (condicionales)
            //     for (Cancion& cancion : catalogo) {
            //         std::cout << cancion.titulo << ": "
            //                    << clasificar_por_reproducciones(cancion.reproducciones)
            //                    << "\n";
            //     }
            //     break;
            // case 4:
            //     // Se descomenta en la seccion 6 (operadores booleanos)
            //     for (Cancion& cancion : catalogo) {
            //         bool recomendable = es_recomendable(cancion.reproducciones, cancion.calificacion);
            //         std::cout << cancion.titulo << ": "
            //                    << (recomendable ? "Recomendable" : "No recomendable")
            //                    << "\n";
            //     }
            //     break;
            // case 5: {
            //     // Se descomenta en la seccion 7 (switch)
            //     std::cout << "Ingresa una calificacion entera de 1 a 5: ";
            //     int calificacion_ingresada = 0;
            //     std::cin >> calificacion_ingresada;
            //     std::cout << interpretar_calificacion(calificacion_ingresada) << "\n";
            //     break;
            // }
            case 6:
                ejecutando = false;
                break;
            default:
                std::cout << "Opcion invalida.\n";
                break;
        }
    }

    std::cout << "Hasta pronto.\n";
    return 0;
}
```

Este es el `main.cpp` que ya tienes abierto. Compílalo tal
cual con `g++ src/main.cpp src/reproductor.cpp -o sonora` y va a
funcionar, aunque todavía le falten piezas.

`for (Cancion& cancion : catalogo)` recorre el vector `catalogo` y
repite el bloque siguiente una vez por cada canción, guardando en
`cancion` la canción de ese turno similar al for de Python. Vas a estudiar este ciclo a fondo en
otras sesiones; por ahora te basta con leerlo como "por cada canción del
catálogo, haz esto".

Fíjate en `case 2` a `case 5`. Cada línea empieza con `//`, lo que la
convierte en un **comentario** que el compilador ignora,
como si esa línea no existiera. Por eso el programa compila aunque esos
`case` mencionen funciones (`registrar_reproduccion`,
`clasificar_por_reproducciones`) que todavía no vas a usar. Cada bloque
comentado trae una nota indicando en qué sección de esta guía lo vas a
descomentar, es decir, quitar el `//` de cada una de sus líneas para
que vuelva a ser código activo. Vas a hacer justo eso en el ejercicio
Avanzado de las secciones 4, 5, 6 y 7.

`bool ejecutando = true;` seguido de `while (ejecutando)` es la
convención que vas a usar en todos los menús. Esta línea de código deja la condición de salida visible en la primera línea del ciclo y evita que tengas que leer todo el cuerpo del
`switch` para saber cuándo termina el programa.

`std::cin >> opcion;` lee lo que el usuario escribe y lo guarda en
`opcion`, el mismo `>>` que usas con `std::cout` pero en dirección
contraria: hacia la variable en lugar de hacia la consola. El `switch`
sobre `opcion` decide qué función de `reproductor.h` llamar según el
número elegido. `case 6` es la única opción completa desde el inicio,
para que veas el patrón de cierre antes de completar las demás. Más adelante se presentan más detalle de la instrucción `switch`.

Si eliges ahora mismo la opción 2, 3, 4 o 5, el programa cae en el
`default` y muestra `"Opcion invalida."`, porque esos `case` todavía
están comentados. Eso cambia sección por sección.

### Ejercicios

🔧 **Consejo de entorno:** compila con
`g++ src/main.cpp src/reproductor.cpp -o sonora` y ejecuta con
`./sonora`.

#### Inducción al error

En el menú de `main.cpp`, cambia `while (ejecutando)` por `while
(true)`, y en `case 6:` deja solo `break;`, quitando por completo la
variable `ejecutando`, incluida su declaración. Compílalo con
`g++ src/main.cpp src/reproductor.cpp -o sonora` y ejecútalo con
`./sonora`, eligiendo la opción 6.

El programa no se cierra. Vuelve a mostrar el menú y sigue pidiendo una
opción, sin importar cuántas veces elijas 6. El `break;` que escribiste
sí se ejecuta, pero está dentro del `switch`, y un `break` dentro de un
`switch` sale únicamente del `switch`, no del `while` que lo contiene.
El programa nunca vuelve a evaluar si debería terminar, porque ninguna
condición del `while` cambió. Con la bandera `ejecutando`, en cambio,
`case 6:` modifica una variable que el `while` sí revisa en cada
vuelta. No importa en qué punto del `switch` ocurra el cambio: la
próxima evaluación de la condición del ciclo detecta el cambio y el
programa termina.

#### Básico

📂 `src/main.cpp`

Compila el esqueleto tal como está, sin modificar nada, y ejecútalo.
Elige la opción 1, luego la opción 2, y por último la opción 6.

```bash
g++ src/main.cpp src/reproductor.cpp -o sonora
./sonora
```

La salida esperada, para las opciones 1, 2 y 6 en ese orden, es:

```
=== Sonora ===
1. Mostrar catalogo
2. Registrar una reproduccion
3. Clasificar una cancion por reproducciones
4. Ver si una cancion es recomendable
5. Interpretar una calificacion (1 a 5)
6. Salir
Elige una opcion: La Gota Fria - Carlos Vives (Vallenato, 1250000 reproducciones)
La Rebelion - Joe Arroyo (Salsa, 82000 reproducciones)
Rio - Bomba Estereo (Electronica, 15300 reproducciones)

=== Sonora ===
1. Mostrar catalogo
2. Registrar una reproduccion
3. Clasificar una cancion por reproducciones
4. Ver si una cancion es recomendable
5. Interpretar una calificacion (1 a 5)
6. Salir
Elige una opcion: Opcion invalida.

=== Sonora ===
1. Mostrar catalogo
2. Registrar una reproduccion
3. Clasificar una cancion por reproducciones
4. Ver si una cancion es recomendable
5. Interpretar una calificacion (1 a 5)
6. Salir
Elige una opcion: Hasta pronto.
```

<details>
<summary>🔓 Ver solución</summary>

No hay código que escribir en este ejercicio. La opción 2 muestra
`"Opcion invalida."` porque su `case` sigue comentado, exactamente el
comportamiento esperado antes de llegar a la sección 4.

</details>

Si eliges la opción 2 y esperabas ver algo distinto de
`"Opcion invalida."`, revisa que no hayas descomentado ese bloque por
accidente. Vas a hacerlo tú mismo, a propósito, en el ejercicio
Avanzado de la sección 4.

---

## 3. Variables locales

En la Sesión 1, cada variable que declarabas vivía suelta dentro de
`main()`, y estaba disponible en cualquier línea posterior de ese mismo
`main()`. Hoy el código empieza a tener varias funciones, y eso cambia
el alcance de una variable. Mira este ejemplo aislado, con su propio
`main()` de prueba, no el `main.cpp` del proyecto de Sonora:

```cpp
#include <iostream>

void mostrar_bienvenida() {
    std::string mensaje = "Bienvenido a Sonora";
    std::cout << mensaje << "\n";
}

int main() {
    mostrar_bienvenida();
    std::cout << mensaje << "\n";
    return 0;
}
```

`mensaje` se declaró dentro de `mostrar_bienvenida()`. Cuando esa
función termina, `mensaje` deja de existir; nunca estuvo disponible
para `main()`, aunque `main()` sea quien llamó a la función. El
compilador lo detiene con un mensaje que ya conoces de la sección
anterior:

```
main.cpp: In function ‘int main()’:
main.cpp:10:18: error: ‘mensaje’ was not declared in this scope
   10 |     std::cout << mensaje << "\n";
      |                  ^~~~~~~
```

Una **variable local** existe solo dentro del bloque `{ }` donde se
declaró. Cuando ese bloque termina, la variable desaparece de la
memoria y su nombre deja de tener significado para el compilador.

> **¿Qué imprime esto?** 
> ```cpp
> void mostrar_genero_favorito() {
>     std::string genero = "Vallenato";
>     std::cout << "Favorito: " << genero << "\n";
> }
>
> void mostrar_genero_actual() {
>     std::string genero = "Salsa";
>     std::cout << "Sonando: " << genero << "\n";
> }
>
> int main() {
>     mostrar_genero_favorito();
>     mostrar_genero_actual();
>     return 0;
> }
> ```
> La salida es:
> ```
> Favorito: Vallenato
> Sonando: Salsa
> ```
> Las dos funciones declaran una variable llamada `genero`, y no hay
> conflicto entre ellas porque cada una vive únicamente dentro de su
> propia función, sin que una vea ni modifique la de la otra.

<img src="img/variables_locales_vs_globales.svg" alt="Diferencia entre variables locales y una variable global" width="447">

💡 **Por qué importa:** que una variable local desaparezca al salir de
su función te permite reutilizar nombres como `cancion`, `total` o
`resultado` en decenas de funciones distintas sin que una choque con
otra. Reusar el mismo nombre en funciones distintas para el mismo tipo
de dato, como `genero` en ambas funciones del ejemplo anterior, es una
práctica normal y esperable, no un descuido. El nombre describe lo que
guarda una variable sin importar en qué función esté, y como cada
variable local vive solo dentro de su propia función, ninguna
interfiere con otra. Cuantas más funciones tenga tu programa, más vas a
depender de esto para no tener que inventar un nombre único por cada
variable de todo el proyecto.

Si necesitas que un valor sobreviva más allá de una función y llegue a
otra, no basta con declararlo dentro. Tienes que pasarlo como parámetro
o retornarlo, como se ve a continuación.

---

## 4. Paso de parámetros: por valor y por referencia

Cuando escribes este ejemplo aislado, con su propio `main()` de prueba
(no el `main.cpp` del proyecto de Sonora):

```cpp
void sumar_reproduccion_valor(int reproducciones) {
    reproducciones = reproducciones + 1;
    std::cout << "Dentro de la funcion: " << reproducciones << "\n";
}

int main() {
    int reproducciones_gota_fria = 1250000;
    sumar_reproduccion_valor(reproducciones_gota_fria);
    std::cout << "Fuera de la funcion: " << reproducciones_gota_fria << "\n";
    return 0;
}
```

La salida es:

```
Dentro de la funcion: 1250001
Fuera de la funcion: 1250000
```

Dentro de la función el valor sube a `1250001`; afuera, la variable
original sigue en `1250000`. `reproducciones` dentro de la función y
`reproducciones_gota_fria` en `main()` son dos espacios de memoria
distintos, porque la función recibió una copia. Esto se llama **paso
por valor**, y es el comportamiento por defecto en C++ cuando declaras
un parámetro sin ningún símbolo adicional. Es lo mismo que entregarle a
alguien una fotocopia de un documento, puede rayar la fotocopia
completa y el original en tu carpeta sigue intacto.

El problema aparece si necesitas que la función modifique el original.
Piensa en `registrar_reproduccion`. Cada vez que alguien reproduce una
canción en Sonora, ese contador tiene que subir en la canción del
catálogo, no en una copia que se descarta al terminar la función.
Retornar el nuevo valor y reasignarlo manualmente en cada llamada sería
tedioso y fácil de olvidar. Para esto existe el **paso por
referencia**. En C++, agregar `&` después del tipo del parámetro le
dice a la función "no me des una copia, dame la variable original".

El siguiente fragmento es un ejemplo aislado, con su propio `main()`
de prueba, no el `main.cpp` real del proyecto.

```cpp
void registrar_reproduccion(Cancion& cancion) {
    cancion.reproducciones = cancion.reproducciones + 1;
}

int main() {
    Cancion rio = {"Rio", "Bomba Estereo", "Electronica", 210, 15300, 3.8};

    std::cout << "Antes: " << rio.reproducciones << "\n";
    registrar_reproduccion(rio);
    std::cout << "Despues: " << rio.reproducciones << "\n";
    return 0;
}
```

```
Antes: 15300
Despues: 15301
```

`rio` cambió directamente, sin que `main()` tuviera que hacer
`rio = registrar_reproduccion(rio)`. La función operó sobre la misma
canción que vive en `main()`, no sobre una copia.

<img src="img/paso_por_referencia.svg" alt="Paso por valor frente a paso por referencia con &amp;" width="492">

⚠️ **Error frecuente:** olvidar el `&` en la declaración del parámetro
y esperar que la función modifique el original de todas formas. De
nuevo, un fragmento de prueba aparte, no el `main.cpp` real:

```cpp
void registrar_reproduccion(Cancion cancion) {  // falta el &
    cancion.reproducciones = cancion.reproducciones + 1;
}

int main() {
    Cancion rio = {"Rio", "Bomba Estereo", "Electronica", 210, 15300, 3.8};
    registrar_reproduccion(rio);
    std::cout << "Reproducciones: " << rio.reproducciones << "\n";
    return 0;
}
```

```
Reproducciones: 15300
```

El programa compila sin ningún error y corre sin fallar. El problema es
que el contador nunca cambia, porque la función trabajó sobre una copia
que desapareció al terminar. Es un error difícil de detectar, porque no
hay ningún mensaje que te apunte al problema: solo un valor que no
cambia como esperabas.

Una referencia (`&`) que no es `const` exige que el argumento sea una
variable, no un valor suelto. Si intentas pasarle un literal o un
número directamente, el compilador marca un error, porque no hay
ninguna variable original a la cual "referenciar":

Este también es un ejemplo aislado, con su propio archivo de prueba,
no el `main.cpp` del proyecto de Sonora. Créalo en una carpeta aparte
si quieres ver el error en tu pantalla; el compilador cita el nombre
`main.cpp` porque así se llamó el archivo de prueba al compilarlo.

```cpp
void incrementar_reproducciones(int& reproducciones) {
    reproducciones = reproducciones + 1;
}

int main() {
    incrementar_reproducciones(82000);
    return 0;
}
```

```
main.cpp: In function ‘int main()’:
main.cpp:6:32: error: cannot bind non-const lvalue reference of type ‘int&’ to an rvalue of type ‘int’
    6 |     incrementar_reproducciones(82000);
      |                                ^~~~~
main.cpp:1:38: note:   initializing argument 1 of ‘void incrementar_reproducciones(int&)’
    1 | void incrementar_reproducciones(int& reproducciones) {
      |                                 ~~~~~^~~~~~~~~~~~~~
```

`82000` no tiene una dirección de memoria propia con nombre; es un
valor temporal. La referencia necesita algo a lo cual apuntar, y un
número no tiene esa información.

Si tu función recibe una canción y necesitas cambiar su contador de reproducciones desde adentro, sin `&` esa canción nunca cambia fuera de
la función. Ese es el problema que resuelve `registrar_reproduccion` en el catálogo de Sonora y que utiliza `&`

### Ejercicios

🔧 **Consejo de entorno:** compila con
`g++ src/main.cpp src/reproductor.cpp -o sonora` y ejecuta con
`./sonora`.

#### Inducción al error

Crea un archivo de prueba aparte, por ejemplo `prueba.cpp`, con este
contenido y compílalo con `g++ prueba.cpp -o prueba`. No lo agregues a
`src/main.cpp`: es un archivo suelto, separado del proyecto de Sonora,
solo para observar el error.

```cpp
#include <iostream>

void incrementar_reproducciones(int& reproducciones) {
    reproducciones = reproducciones + 1;
}

int main() {
    incrementar_reproducciones(82000);
    return 0;
}
```

¿Qué dice el error? ¿Por qué una referencia no acepta el literal
`82000` como argumento, cuando ese mismo literal sí sería válido si el
parámetro fuera `int reproducciones` (por valor)?

#### Básico

📂 `src/reproductor.cpp`

Reemplaza el cuerpo de `registrar_reproduccion(Cancion& cancion)` para
que sume 1 al campo `reproducciones` de la canción recibida.

Recuerda que C++ no permite más de un `main()` en el mismo programa
compilado, y `src/main.cpp` ya tiene el suyo, con el menú completo de
Sonora. Para probar `registrar_reproduccion` de forma aislada, antes de
conectarla al menú real en el ejercicio Avanzado, tienes dos opciones:
escribe el `main()` de prueba de abajo en un archivo aparte (por
ejemplo `prueba.cpp`, compilado junto con `reproductor.cpp`), o
reemplaza temporalmente el contenido de `src/main.cpp` mientras
pruebas. Si eliges la segunda opción, restaura el menú completo de
`main.cpp` antes de seguir con el resto de la guía.

Prueba con este bloque temporal:

```cpp
int main() {
    Cancion rio = {"Rio", "Bomba Estereo", "Electronica", 210, 15300, 3.8};

    std::cout << "Antes: " << rio.reproducciones << "\n";
    registrar_reproduccion(rio);
    std::cout << "Despues: " << rio.reproducciones << "\n";
    return 0;
}
```

Si lo escribes en un archivo de prueba aparte, compílalo con
`g++ prueba.cpp src/reproductor.cpp -o prueba` y ejecuta con
`./prueba`. Si reemplazas temporalmente `src/main.cpp`, compílalo con
`g++ src/main.cpp src/reproductor.cpp -o sonora` y ejecuta con
`./sonora`.

La salida esperada es:

```
Antes: 15300
Despues: 15301
```

<details>
<summary>🔓 Ver solución</summary>

```cpp
void registrar_reproduccion(Cancion& cancion) {
    cancion.reproducciones = cancion.reproducciones + 1;
}
```

</details>

#### Intermedio

📂 `src/reproductor.h` y `src/reproductor.cpp`

Agrega una función nueva `registrar_varias_reproducciones(Cancion&
cancion, int cantidad)` que sume `cantidad` reproducciones de una sola
vez, también por referencia. Declárala en el `.h` con su comentario
Doxygen e impleméntala en el `.cpp`.

Igual que en el ejercicio anterior, este `main()` es temporal para
probar la función sola: escríbelo en un archivo de prueba aparte o
reemplaza por un momento `src/main.cpp`, y restáuralo después.

```cpp
int main() {
    Cancion rio = {"Rio", "Bomba Estereo", "Electronica", 210, 15300, 3.8};

    std::cout << "Antes: " << rio.reproducciones << "\n";
    registrar_varias_reproducciones(rio, 500);
    std::cout << "Despues: " << rio.reproducciones << "\n";
    return 0;
}
```

Si lo escribes en un archivo de prueba aparte, compílalo con
`g++ prueba.cpp src/reproductor.cpp -o prueba` y ejecuta con
`./prueba`. Si reemplazas temporalmente `src/main.cpp`, compílalo con
`g++ src/main.cpp src/reproductor.cpp -o sonora` y ejecuta con
`./sonora`.

La salida esperada es:

```
Antes: 15300
Despues: 15800
```

<details>
<summary>🔓 Ver solución</summary>

```cpp
// En reproductor.h:
/**
 * Suma varias reproducciones de una sola vez a la cancion recibida.
 *
 * @param cancion Cancion cuyo contador se incrementa.
 * @param cantidad Numero de reproducciones a sumar.
 */
void registrar_varias_reproducciones(Cancion& cancion, int cantidad);

// En reproductor.cpp:
void registrar_varias_reproducciones(Cancion& cancion, int cantidad) {
    cancion.reproducciones = cancion.reproducciones + cantidad;
}
```

</details>

#### Avanzado

📂 `src/main.cpp`

Con `registrar_reproduccion` ya implementada, descomenta el bloque de
`case 2:` en el menú de `main.cpp` (quítale el `//` a cada una de sus
líneas). Vas a ver `catalogo[0]`, que accede al primer elemento del
vector igual que `lista[0]` en Python, el índice también empieza en
cero. Por ahora te basta con leerlo como "la primera canción del
catálogo"; vas a estudiar los índices a fondo más adelante.

```cpp
case 2:
    std::cout << "Antes: " << catalogo[0].reproducciones << "\n";
    registrar_reproduccion(catalogo[0]);
    std::cout << "Despues: " << catalogo[0].reproducciones << "\n";
    break;
```

Compila con `g++ src/main.cpp src/reproductor.cpp -o sonora` y ejecuta
con `./sonora`.

La salida esperada al elegir la opción 2 (con `catalogo[0]` en
`1250000` reproducciones) es:

```
Antes: 1250000
Despues: 1250001
```

<details>
<summary>🔓 Ver solución</summary>

```cpp
case 2:
    std::cout << "Antes: " << catalogo[0].reproducciones << "\n";
    registrar_reproduccion(catalogo[0]);
    std::cout << "Despues: " << catalogo[0].reproducciones << "\n";
    break;
```

</details>

#### Reto

Diseña una función `transferir_reproducciones(Cancion& origen, Cancion&
destino, int cantidad)` que reste `cantidad` del contador de `origen` y
la sume al de `destino`, simulando una corrección de conteo entre dos
canciones. Decide tú qué debería pasar si `cantidad` es mayor que las
reproducciones de `origen`.

<details>
<summary>🧭 Pistas</summary>

- Los dos parámetros `Cancion` necesitan `&` porque la función
  modifica ambas canciones originales, no una copia de cada una.
- Antes de restar `cantidad` de `origen.reproducciones`, decide qué
  condición evita que ese contador quede en un número negativo.
- Prueba tu función con una `cantidad` mayor a las reproducciones de
  `origen` y revisa qué hace tu condición en ese caso antes de darla
  por terminada.

</details>

Cuando termines tu solución, compílala con
`g++ src/main.cpp src/reproductor.cpp -o sonora` y ejecuta con
`./sonora`.

---

## 5. Condicionales simples, anidados y encadenados

Sonora necesita decidir, para cada canción del catálogo, si es
`"Viral"`, `"Popular"`, `"Emergente"` o `"Nueva"`, según su número de
reproducciones. Cuando hay más de dos caminos posibles, necesitas
encadenar comparaciones porque un solo condicional no alcanza.

```cpp
std::string clasificar_por_reproducciones(int reproducciones) {
    if (reproducciones >= 1000000) {
        return "Viral";
    } else if (reproducciones >= 100000) {
        return "Popular";
    } else if (reproducciones >= 10000) {
        return "Emergente";
    } else {
        return "Nueva";
    }
}
```

```cpp
std::cout << clasificar_por_reproducciones(1250000) << "\n";  // Viral
std::cout << clasificar_por_reproducciones(250000) << "\n";   // Popular
std::cout << clasificar_por_reproducciones(45000) << "\n";    // Emergente
std::cout << clasificar_por_reproducciones(500) << "\n";      // Nueva
```

Cada `else if` solo se evalúa si el `if` (o el `else if`) anterior fue
falso. En cuanto una condición es verdadera, el resto de la cadena se
salta por completo, y ese orden importa más de lo que parece.

> **¿Cuál es el error?** Esta versión de la misma función revisa las
> condiciones en un orden distinto.
> ```cpp
> std::string clasificar_por_reproducciones(int reproducciones) {
>     if (reproducciones >= 10000) {
>         return "Emergente";
>     } else if (reproducciones >= 100000) {
>         return "Popular";
>     } else if (reproducciones >= 1000000) {
>         return "Viral";
>     } else {
>         return "Nueva";
>     }
> }
>
> std::cout << clasificar_por_reproducciones(1250000) << "\n";
> ```
> La salida es `Emergente`, no `Viral`. Una canción con 1 250 000
> reproducciones también cumple `reproducciones >= 10000`, y como esa
> condición aparece primero en la cadena, el `if` la captura ahí y
> nunca llega a revisar si también califica para "Viral". En una
> cadena de `else if`, las condiciones más específicas (los umbrales
> más altos) siempre van primero.

Los condicionales también se **anidan**. Un `if` dentro de otro `if`
permite tomar una segunda decisión solo cuando la primera ya se
cumplió.

```cpp
void mostrar_estado_genero(std::string genero, int reproducciones) {
    if (genero == "Vallenato") {
        if (reproducciones >= 500000) {
            std::cout << "Vallenato en tendencia\n";
        } else {
            std::cout << "Vallenato en catalogo\n";
        }
    } else {
        std::cout << "Otro genero\n";
    }
}
```

```cpp
mostrar_estado_genero("Vallenato", 1250000);  // Vallenato en tendencia
mostrar_estado_genero("Vallenato", 8000);     // Vallenato en catalogo
mostrar_estado_genero("Salsa", 900000);       // Otro genero
```

El `if` interior solo se evalúa cuando `genero == "Vallenato"` ya fue
verdadero. Para cualquier otro género, Sonora ni siquiera revisa las
reproducciones.

### Cuándo usar cada forma

Las tres formas resuelven el mismo problema general, decidir qué hacer
según una condición, pero cada una encaja mejor con un tipo distinto de
decisión.

| Si tu decisión depende de... | Usa | Ejemplo en Sonora |
|---|---|---|
| Una sola condición, con o sin alternativa | `if` simple (con o sin `else`) | ¿La canción está disponible offline? |
| Una condición que solo aplica dentro de otra | `if` anidado, máximo dos niveles | Dentro de un género, revisar reproducciones |
| Varios rangos o categorías mutuamente excluyentes | Cadena de `else if` | Clasificar en Viral, Popular, Emergente o Nueva |

Un `if` simple alcanza cuando la pregunta tiene una sola respuesta de
sí o no. Anidar tiene sentido cuando la segunda pregunta solo importa
si la primera ya se cumplió, como en `mostrar_estado_genero`, donde
revisar las reproducciones no tiene sentido si la canción ni siquiera
es Vallenato. Una cadena de `else if` funciona mejor cuando estás
repartiendo un valor entre varias categorías posibles, como los cuatro
niveles de popularidad de `clasificar_por_reproducciones`.

Anidar más de dos niveles empieza a ser difícil de seguir a simple
vista. Mira esta función que revisa género, reproducciones y
calificación con tres niveles de anidamiento:

```cpp
void evaluar_cancion(std::string genero, int reproducciones, double calificacion) {
    if (genero == "Vallenato") {
        if (reproducciones >= 100000) {
            if (calificacion >= 4.0) {
                std::cout << "Vallenato destacado\n";
            } else {
                std::cout << "Vallenato popular\n";
            }
        } else {
            std::cout << "Vallenato emergente\n";
        }
    } else {
        std::cout << "Otro genero\n";
    }
}
```

Combinar las condiciones con `&&` (and o y) simplifica a los primeros dos
niveles en una cadena de `else if` más fácil de seguir:

```cpp
void evaluar_cancion(std::string genero, int reproducciones, double calificacion) {
    if (genero == "Vallenato" && reproducciones >= 100000 && calificacion >= 4.0) {
        std::cout << "Vallenato destacado\n";
    } else if (genero == "Vallenato" && reproducciones >= 100000) {
        std::cout << "Vallenato popular\n";
    } else if (genero == "Vallenato") {
        std::cout << "Vallenato emergente\n";
    } else {
        std::cout << "Otro genero\n";
    }
}
```

Las dos versiones producen el mismo resultado para
cualquier combinación de género, reproducciones y calificación. Si te
encuentras escribiendo un tercer nivel de `if` anidado, casi siempre
puedes reescribir la condición como una cadena de `else if` más clara
de seguir.

⚠️ **Error frecuente:** al simplificar un anidamiento, es fácil perder
de vista una condición que estaba implícita en el nivel exterior. Esta
versión intenta la misma simplificación, pero se le olvidó volver a
comprobar el género en la segunda rama:

```cpp
void evaluar_cancion(std::string genero, int reproducciones, double calificacion) {
    if (genero == "Vallenato" && reproducciones >= 100000 && calificacion >= 4.0) {
        std::cout << "Vallenato destacado\n";
    } else if (reproducciones >= 100000) {          // le falta genero == "Vallenato"
        std::cout << "Vallenato popular\n";
    } else if (genero == "Vallenato") {
        std::cout << "Vallenato emergente\n";
    } else {
        std::cout << "Otro genero\n";
    }
}

evaluar_cancion("Salsa", 900000, 4.2);
```

```
Vallenato popular
```

Una canción de Salsa con 900 000 reproducciones queda etiquetada como
"Vallenato popular", porque la segunda rama solo revisó las
reproducciones y olvidó que, en el `if` anidado original, esa
comparación vivía dentro del `if (genero == "Vallenato")` exterior. Al
aplanar un anidamiento con `&&`, cada rama nueva necesita repetir
explícitamente todas las condiciones que antes venían heredadas del
nivel de arriba.

⚠️ **Error frecuente:** confundir `=` (asignación) con `==`
(comparación) dentro de un `if`. Con tipos como `std::string`, el
compilador lo detiene:

```cpp
std::string genero = "Salsa";
if (genero = "Vallenato") {
    std::cout << "Es vallenato\n";
} else {
    std::cout << "No es vallenato\n";
}
```

```
main.cpp: In function ‘int main()’:
main.cpp:6:16: error: could not convert ‘genero.std::__cxx11::basic_string<char>::operator=(((const char*)"Vallenato"))’ from ‘std::__cxx11::basic_string<char>’ to ‘bool’
    6 |     if (genero = "Vallenato") {
      |         ~~~~~~~^~~~~~~~~~~~~
      |                |
      |                std::__cxx11::basic_string<char>
```

El `if` necesita una expresión que se pueda interpretar como `bool`.
Asignar un `std::string` no produce un `bool`, de modo que el
compilador se detiene aquí. Con tipos numéricos como `int` este mismo
descuido sí compila, porque una asignación entera se puede convertir a
`bool`, y ahí el error es mucho más difícil de encontrar: el `if` deja
de comparar y en su lugar sobrescribe la variable original.

Un `if` sin `else` también puede esconder un error, cuando en realidad
necesitabas cubrir el caso contrario. Mira esta función que etiqueta
una canción como viral:

```cpp
std::string etiqueta = "";
if (reproducciones >= 1000000) {
    etiqueta = "Viral";
}
std::cout << "Etiqueta: " << etiqueta << "\n";
```

Con `reproducciones = 5000`, la salida es:

```
Etiqueta: 
```

`etiqueta` queda vacía porque el `if` nunca entra, y no hay ningún
`else` que le asigne un valor por defecto como `"No viral"`. El
programa no falla: simplemente imprime una etiqueta en blanco, y nada
en pantalla avisa que faltó cubrir ese caso.

Si inviertes el orden de un `else if`, confundes `=` con `==`, o dejas
un `if` sin el `else` que el caso contrario necesitaba, el programa
sigue corriendo sin mostrar errores. Solo clasifica canciones mal, y
nada en pantalla avisa que eso pasó.

### Ejercicios

🔧 **Consejo de entorno:** compila con
`g++ src/main.cpp src/reproductor.cpp -o sonora` y ejecuta con
`./sonora`.

#### Inducción al error

Compila este fragmento aislado, en un archivo de prueba propio, no en
`src/main.cpp`:

```cpp
#include <iostream>
#include <string>

int main() {
    std::string genero = "Salsa";
    if (genero = "Vallenato") {
        std::cout << "Es vallenato\n";
    }
    return 0;
}
```

Guárdalo como `prueba.cpp`, compílalo con `g++ prueba.cpp -o prueba` y
ejecuta con `./prueba`.

¿Qué dice el error exactamente? ¿Qué tendría que cambiar en la línea
del `if` para que compile y compare en lugar de asignar?

#### Básico

📂 `src/reproductor.cpp`

Reemplaza el cuerpo de `clasificar_por_reproducciones(int
reproducciones)` con la cadena de `if` / `else if` / `else` que
clasifica en `"Viral"`, `"Popular"`, `"Emergente"` o `"Nueva"` según
los umbrales de esta sección.

Prueba con:

```cpp
std::cout << clasificar_por_reproducciones(1250000) << "\n";
std::cout << clasificar_por_reproducciones(250000) << "\n";
std::cout << clasificar_por_reproducciones(45000) << "\n";
std::cout << clasificar_por_reproducciones(500) << "\n";
```

Agrega esas líneas de prueba dentro de `main()` (de forma temporal, o
en un archivo de prueba aparte). Compila con
`g++ src/main.cpp src/reproductor.cpp -o sonora` y ejecuta con
`./sonora`.

La salida esperada es:

```
Viral
Popular
Emergente
Nueva
```

<details>
<summary>🔓 Ver solución</summary>

```cpp
std::string clasificar_por_reproducciones(int reproducciones) {
    if (reproducciones >= 1000000) {
        return "Viral";
    } else if (reproducciones >= 100000) {
        return "Popular";
    } else if (reproducciones >= 10000) {
        return "Emergente";
    } else {
        return "Nueva";
    }
}
```

</details>

#### Intermedio

**¿Qué imprime esto?** Antes de compilarlo, decide qué esperas ver.

```cpp
std::string clasificar_estricto(int reproducciones) {
    if (reproducciones > 10000) {
        return "Emergente";
    }
    if (reproducciones > 100000) {
        return "Popular";
    }
    if (reproducciones > 1000000) {
        return "Viral";
    }
    return "Nueva";
}

std::cout << clasificar_estricto(1250000) << "\n";
```

Para verificarlo, guarda el fragmento completo (con su propio `main()`
y `#include <iostream>`/`<string>`) como `prueba.cpp`, compílalo con
`g++ prueba.cpp -o prueba` y ejecuta con `./prueba`.

<details>
<summary>🔓 Ver solución</summary>

Imprime `Emergente`. Aunque cada comparación usa `if` por separado en
lugar de `else if`, el primer `if` ya tiene un `return`, y la función
termina ahí mismo sin llegar a evaluar los otros dos. Sin `else if`,
cada `if` se comporta como si fuera independiente, pero el `return`
dentro del primero corta la ejecución antes de que eso importe. El
resultado es el mismo problema que con la cadena de `else if` en el
orden incorrecto: la condición más amplia captura el caso antes que la
más específica.

</details>

#### Avanzado

📂 `src/main.cpp`

Con `clasificar_por_reproducciones` ya implementada, descomenta el
bloque de `case 3:` en el menú de `main.cpp`:

```cpp
case 3:
    for (Cancion& cancion : catalogo) {
        std::cout << cancion.titulo << ": "
                   << clasificar_por_reproducciones(cancion.reproducciones)
                   << "\n";
    }
    break;
```

Compila con `g++ src/main.cpp src/reproductor.cpp -o sonora` y ejecuta
con `./sonora`.

La salida esperada al elegir la opción 3 es:

```
La Gota Fria: Viral
La Rebelion: Emergente
Rio: Emergente
```

<details>
<summary>🔓 Ver solución</summary>

```cpp
case 3:
    for (Cancion& cancion : catalogo) {
        std::cout << cancion.titulo << ": "
                   << clasificar_por_reproducciones(cancion.reproducciones)
                   << "\n";
    }
    break;
```

</details>

#### Reto

Escribe una función `necesita_atencion(std::string genero, int
reproducciones, bool reportada)` que combine condicionales anidados con
al menos una condición booleana (`&&` u `||`, que vas a formalizar en
la sección 6) para decidir si una canción necesita revisión editorial.
Por ejemplo: cualquier canción reportada, o una canción de un género
distinto de "Vallenato" con menos de 100 reproducciones. Decide tú las
reglas exactas.


<summary>🧭 Pistas</summary>

- Empieza por la condición más simple: cualquier canción con
  `reportada` en `true` necesita atención, sin importar las demás
  condiciones.
- Para la segunda regla, combina `genero != "Vallenato"` con
  `reproducciones < 100` usando `&&`.
- Une las dos reglas con `||` y revisa con paréntesis que cada mitad
  agrupe exactamente las condiciones que quieres.

Cuando termines tu solución, compílala con
`g++ src/main.cpp src/reproductor.cpp -o sonora` y ejecuta con
`./sonora`.

---

## 6. Operadores booleanos

Clasificar por reproducciones responde una pregunta. Recomendar una
canción para la portada de Sonora responde dos preguntas a la vez.
¿Tiene suficientes reproducciones **y** además una buena calificación?
Ninguna condición por separado alcanza; necesitas combinarlas.

```cpp
bool es_recomendable(int reproducciones, double calificacion) {
    return reproducciones > 50000 && calificacion > 4.0;
}
```

```cpp
std::cout << std::boolalpha;
std::cout << es_recomendable(1250000, 4.6) << "\n";  // true
std::cout << es_recomendable(82000, 3.5) << "\n";    // false
std::cout << es_recomendable(200, 4.9) << "\n";      // false
```

`&&` (**y**) solo es verdadero si las dos condiciones lo son. La
segunda canción tiene bastantes reproducciones pero una calificación
baja, y eso ya descarta la recomendación completa. Con `&&`, basta con
que una condición falle para que todo el resultado sea `false`.

`||` (**o**) es verdadero si al menos una de las condiciones lo es.
Sirve para marcar una canción para revisión cuando cualquiera de dos
señales de alerta aparece.

```cpp
bool necesita_revision(int reproducciones, bool reportada) {
    return reproducciones < 100 || reportada;
}
```

```cpp
std::cout << necesita_revision(50, false) << "\n";      // true
std::cout << necesita_revision(900000, true) << "\n";   // true
std::cout << necesita_revision(900000, false) << "\n";  // false
```

`!` (**no**) invierte un valor booleano. Es útil cuando la condición
natural de tu código es la contraria a la que necesitas preguntar:

```cpp
bool disponible_offline = false;
if (!disponible_offline) {
    std::cout << "No esta disponible sin conexion\n";
}
```

Esta tabla resume el resultado de combinar dos condiciones, `a` y `b`,
con cada operador:

| `a` | `b` | `a && b` | `a \|\| b` |
|---|---|---|---|
| `true` | `true` | `true` | `true` |
| `true` | `false` | `false` | `true` |
| `false` | `true` | `false` | `true` |
| `false` | `false` | `false` | `false` |

`!a` simplemente invierte el valor de `a`: `!true` es `false`, y
`!false` es `true`.

> **¿Qué imprime esto?**
> ```cpp
> int reproducciones = 60000;
> double calificacion = 3.9;
> bool recomendable = reproducciones > 50000 && calificacion > 4.0;
> std::cout << std::boolalpha << recomendable << "\n";
> ```
> Imprime `false`. La primera condición (`60000 > 50000`) es
> verdadera, pero la segunda (`3.9 > 4.0`) no lo es, y `&&` exige que
> ambas se cumplan.

### Cuando mezclas `&&` y `||`, los paréntesis deciden el resultado

`&&` tiene más prioridad que `||`, igual que la multiplicación tiene
más prioridad que la suma en una expresión aritmética. En una expresión
sin paréntesis como `a || b && c`, C++ evalúa primero `b && c`, y solo
después combina ese resultado con `a` usando `||`. Es lo mismo que si
hubieras escrito `a || (b && c)`.

Sonora decide si promocionar una canción en la portada con esta regla:
"está en la playlist oficial, o es de género Vallenato con buena
calificación".

```cpp
bool en_playlist_oficial = true;
bool genero_es_vallenato = false;
bool calificacion_alta = false;

bool promocionar = en_playlist_oficial || genero_es_vallenato && calificacion_alta;
std::cout << std::boolalpha << promocionar << "\n";  // true
```

Aquí `promocionar` da `true`, porque `en_playlist_oficial` ya alcanza,
sin importar que las otras dos condiciones sean falsas. Si en lugar de
esa regla querías decir "está en la playlist oficial o es de género
Vallenato, y además tiene buena calificación", necesitas paréntesis
explícitos para agrupar el `||` primero:

```cpp
bool promocionar = (en_playlist_oficial || genero_es_vallenato) && calificacion_alta;
std::cout << std::boolalpha << promocionar << "\n";  // false
```

Con los mismos tres valores, esta versión da `false`, porque aunque
`en_playlist_oficial` es verdadero, `calificacion_alta` es falso, y el
`&&` exterior exige que ambos lados se cumplan. La única diferencia
entre las dos versiones son los paréntesis, y el resultado cambia por
completo.

✅ **Buena práctica:** cuando una expresión mezcla `&&` y `||` en la
misma línea, agrega paréntesis aunque la precedencia por defecto ya
haga lo que necesitas. Le ahorra a quien lea el código, incluido tú
mismo unas semanas después, tener que recordar de memoria cuál operador
se evalúa primero.

💡 **Por qué importa:** con `&&`, en cuanto la primera condición es
falsa, C++ ni siquiera evalúa la segunda, porque el resultado final ya
está decidido. Esto se llama evaluación de cortocircuito, y es la razón
por la que puedes escribir con seguridad algo como
`indice < catalogo.size() && catalogo[indice].reproducciones > 0`. Si
`indice` está fuera de rango, la primera condición falla y la segunda,
que sería insegura, nunca se ejecuta.

### Ejercicios

🔧 **Consejo de entorno:** compila con
`g++ src/main.cpp src/reproductor.cpp -o sonora` y ejecuta con
`./sonora`.

#### Inducción al error

Compila y corre este fragmento aislado, en un archivo de prueba
separado del proyecto:

```cpp
#include <iostream>

int main() {
    bool disponible_offline = false;
    if (disponible_offline = true) {
        std::cout << "Disponible\n";
    } else {
        std::cout << "No disponible\n";
    }
    std::cout << std::boolalpha << disponible_offline << "\n";
    return 0;
}
```

Guárdalo como `prueba.cpp`, compílalo con `g++ prueba.cpp -o prueba` y
ejecuta con `./prueba`.

La salida es:

```
Disponible
true
```

El compilador no marca ningún error, a diferencia del ejemplo con
`std::string` de la sección 5. Con `bool`, la expresión
`disponible_offline = true` es una asignación que además produce el
valor `true` como resultado, y el `if` la acepta sin marcar ningún
error. El programa entra siempre al bloque `Disponible`, sin importar
el valor que tuviera `disponible_offline` antes, y además deja la
variable sobrescrita en `true` de forma permanente. ¿Qué cambio en una
sola línea corrige el error y deja la variable intacta si el `if` no
debía modificarla?

#### Básico

📂 `src/reproductor.cpp`

Reemplaza el cuerpo de `es_recomendable(int reproducciones, double
calificacion)` para que retorne `true` solo si `reproducciones > 50000`
**y** `calificacion > 4.0`.

Prueba con:

```cpp
std::cout << std::boolalpha;
std::cout << es_recomendable(1250000, 4.6) << "\n";
std::cout << es_recomendable(82000, 3.5) << "\n";
std::cout << es_recomendable(200, 4.9) << "\n";
```

Agrega esas líneas de prueba dentro de `main()` (de forma temporal, o
en un archivo de prueba aparte). Compila con
`g++ src/main.cpp src/reproductor.cpp -o sonora` y ejecuta con
`./sonora`.

La salida esperada es:

```
true
false
false
```

<details>
<summary>🔓 Ver solución</summary>

```cpp
bool es_recomendable(int reproducciones, double calificacion) {
    return reproducciones > 50000 && calificacion > 4.0;
}
```

</details>

#### Intermedio

Sin compilar todavía, predice qué imprime cada línea, y después
verifica compilando:

```cpp
bool en_playlist_oficial = false;
bool genero_es_vallenato = true;
bool calificacion_alta = true;

std::cout << std::boolalpha;
std::cout << (en_playlist_oficial || genero_es_vallenato && calificacion_alta) << "\n";
std::cout << ((en_playlist_oficial || genero_es_vallenato) && calificacion_alta) << "\n";
```

Para verificarlo, guarda el fragmento completo (con su propio `main()`
y `#include <iostream>`) como `prueba.cpp`, compílalo con
`g++ prueba.cpp -o prueba` y ejecuta con `./prueba`.

La salida esperada es:

```
true
true
```

<details>
<summary>🔓 Ver solución</summary>

Con estos tres valores, ambas líneas dan `true`, aunque agrupen los
operadores distinto. `genero_es_vallenato && calificacion_alta` ya es
`true` por sí solo, y el `||` con `en_playlist_oficial` (falso) no
cambia el resultado en la primera línea. `(en_playlist_oficial ||
genero_es_vallenato)` también da `true`, porque `genero_es_vallenato`
alcanza, y el `&&` con `calificacion_alta` (verdadero) también da
`true`. Los paréntesis no siempre cambian el resultado: depende de los
valores concretos, y eso hace más fácil no notar el error cuando sí
importan, como en el ejemplo de la sección anterior con
`en_playlist_oficial = true`.

</details>

#### Avanzado

📂 `src/main.cpp`

Con `es_recomendable` ya implementada, descomenta el bloque de `case
4:` en el menú de `main.cpp`:

```cpp
case 4:
    for (Cancion& cancion : catalogo) {
        bool recomendable = es_recomendable(cancion.reproducciones, cancion.calificacion);
        std::cout << cancion.titulo << ": "
                   << (recomendable ? "Recomendable" : "No recomendable")
                   << "\n";
    }
    break;
```

Compila con `g++ src/main.cpp src/reproductor.cpp -o sonora` y ejecuta
con `./sonora`.

La salida esperada al elegir la opción 4 es:

```
La Gota Fria: Recomendable
La Rebelion: Recomendable
Rio: No recomendable
```

<details>
<summary>🔓 Ver solución</summary>

```cpp
case 4:
    for (Cancion& cancion : catalogo) {
        bool recomendable = es_recomendable(cancion.reproducciones, cancion.calificacion);
        std::cout << cancion.titulo << ": "
                   << (recomendable ? "Recomendable" : "No recomendable")
                   << "\n";
    }
    break;
```

</details>

#### Reto

Agrega un cuarto criterio a `es_recomendable`. Una canción también puede
ser recomendable si su género es `"Vallenato"` **o** cumple los dos
criterios originales, usando `||` para combinar esa condición adicional
con las que ya tienes, y paréntesis para dejar explícito el orden.
Decide tú qué firma necesita la función para recibir el género.

<details>
<summary>🧭 Pistas</summary>

- Agrega un parámetro nuevo a la función para recibir el género de la
  canción.
- La condición completa combina el criterio nuevo
  (`genero == "Vallenato"`) con los dos criterios existentes unidos por
  `&&`; usa paréntesis para dejar claro qué se agrupa primero.
- Prueba tu función con una canción de género Vallenato que no cumpla
  ni reproducciones ni calificación, y confirma que el resultado sea
  `true`.

</details>

Cuando termines tu solución, compílala con
`g++ src/main.cpp src/reproductor.cpp -o sonora` y ejecuta con
`./sonora`.

---

## 7. switch

Interpretar una calificación de 1 a 5 con una cadena de `if` / `else
if` funciona, pero cuando todas las condiciones comparan la misma
variable contra valores exactos, no rangos, C++ ofrece una estructura
más directa: el **`switch`**.

Antes de ver un ejemplo completo, conviene identificar cada parte de
la sintaxis. El diagrama usa el `switch (opcion)` que ya tienes en
`src/main.cpp`, dentro del menú de Sonora:

![Partes de la instrucción switch, con anotaciones sobre el switch real de src/main.cpp](img/switch_partes.svg)

Con las partes identificadas, mira ahora cómo se ejecuta un `switch`
completo, paso a paso, con `interpretar_calificacion`:

![Sintaxis de switch explicada sobre interpretar_calificacion](img/switch_sintaxis.svg)

```cpp
std::string interpretar_calificacion(int calificacion_redondeada) {
    switch (calificacion_redondeada) {
        case 5:
            return "Excelente";
        case 4:
            return "Buena";
        case 3:
            return "Regular";
        case 2:
            return "Baja";
        case 1:
            return "Muy baja";
        default:
            return "Calificacion invalida";
    }
}
```

```cpp
std::cout << interpretar_calificacion(5) << "\n";  // Excelente
std::cout << interpretar_calificacion(3) << "\n";  // Regular
std::cout << interpretar_calificacion(9) << "\n";  // Calificacion invalida
```

`switch` evalúa `calificacion_redondeada` una sola vez y salta
directamente al `case` que coincide, sin revisar los anteriores uno por
uno como haría una cadena de `else if`. `default` cubre cualquier valor
que no coincida con ningún `case`, el equivalente al `else` final.

`switch` solo funciona con tipos enteros (`int`, `char`, `enum`), nunca
con `std::string` ni con `double`. Por eso `interpretar_calificacion`
recibe un entero ya redondeado, no la calificación original con
decimales:

```cpp
int redondear_calificacion(double calificacion) {
    return static_cast<int>(calificacion + 0.5);
}

std::cout << interpretar_calificacion(redondear_calificacion(4.6)) << "\n";  // Excelente
std::cout << interpretar_calificacion(redondear_calificacion(3.8)) << "\n";  // Buena
```

> **¿Cuál es el error?**
> ```cpp
> std::string genero = "Salsa";
> switch (genero) {
>     case "Salsa":
>         std::cout << "Es salsa\n";
>         break;
>     default:
>         std::cout << "Otro genero\n";
> }
> ```
> ```
> main.cpp: In function ‘int main()’:
> main.cpp:6:13: error: switch quantity not an integer
>     6 |     switch (genero) {
>       |             ^~~~~~
> ```
> `switch` necesita una cantidad entera para saltar directamente al
> `case` correcto; un `std::string` no cabe en esa categoría. Para
> clasificar por género tendrías que usar una cadena de `if` / `else
> if` comparando con `==`, como viste en la sección 5.

⚠️ **Error frecuente:** olvidar el `break` al final de un `case`. Sin
`return` ni `break`, la ejecución no se detiene en el `case` que
coincidió: sigue cayendo hacia los `case` siguientes, ejecutando su
código también. Esto se llama **fall-through**, y lo puedes comprobar
con este ejemplo aislado, con su propio `main()` de prueba, no el
`main.cpp` del proyecto:

```cpp
void mostrar_etiqueta_calificacion(int calificacion_redondeada) {
    switch (calificacion_redondeada) {
        case 5:
            std::cout << "Excelente\n";
        case 4:
            std::cout << "Buena\n";
        case 3:
            std::cout << "Regular\n";
        default:
            std::cout << "Sin clasificar\n";
    }
}

int main() {
    mostrar_etiqueta_calificacion(5);
    return 0;
}
```

```
Excelente
Buena
Regular
Sin clasificar
```

El programa compila sin errores y corre sin fallar. El problema es que
`mostrar_etiqueta_calificacion(5)` debería imprimir solo `Excelente`, y en
cambio imprime las cuatro líneas. Cada `case` al que le faltó el
`break` dejó que la ejecución cayera al siguiente, en cascada, hasta
llegar al `default`. Cuando cada función retorna con `return` (como
`interpretar_calificacion`), el fall-through no puede ocurrir, porque la
función ya terminó en cuanto entra al `case` correcto. El riesgo
aparece en los `switch` que usan `std::cout` o modifican variables en
lugar de retornar directamente.

Si un `switch` te imprime más líneas de las que esperabas, revisa
primero si a algún `case` de arriba le falta su `break`.

🎓 **¿Sabías qué?** Go, un lenguaje creado años después que C++,
invirtió esta regla en su propio `switch`: no cae al siguiente `case` a
menos que agregues la palabra `fallthrough` de forma explícita. Esa
decisión de diseño responde al mismo error que acabas de ver: un
`break` olvidado que se detecta solo al ejecutar el programa, nunca al
compilarlo.

### Ejercicios

En clase resuelves el ejercicio Básico. Intermedio,
Avanzado y Reto quedan de práctica en casa.

🔧 **Consejo de entorno:** compila con
`g++ src/main.cpp src/reproductor.cpp -o sonora` y ejecuta con
`./sonora`.

#### Inducción al error

Igual que en el ejemplo anterior, compila y corre este fragmento
aislado:

```cpp
#include <iostream>

void mostrar_etiqueta_calificacion(int calificacion_redondeada) {
    switch (calificacion_redondeada) {
        case 5:
            std::cout << "Excelente\n";
        case 4:
            std::cout << "Buena\n";
        case 3:
            std::cout << "Regular\n";
        default:
            std::cout << "Sin clasificar\n";
    }
}

int main() {
    mostrar_etiqueta_calificacion(5);
    return 0;
}
```

Guárdalo como `prueba.cpp`, compílalo con `g++ prueba.cpp -o prueba` y
ejecuta con `./prueba`.

El compilador no muestra ningún error. ¿Qué imprime el programa al
correrlo, y qué línea de código exacta hay que agregar, y en dónde,
para que solo imprima `Excelente`?

#### Básico

📂 `src/reproductor.cpp`

Reemplaza el cuerpo de `interpretar_calificacion(int
calificacion_redondeada)` con un `switch` que retorne la etiqueta
correspondiente a cada valor de 1 a 5, y `"Calificacion invalida"` en
cualquier otro caso.

Prueba con:

```cpp
std::cout << interpretar_calificacion(5) << "\n";
std::cout << interpretar_calificacion(3) << "\n";
std::cout << interpretar_calificacion(9) << "\n";
```

Agrega esas líneas de prueba dentro de `main()` (de forma temporal, o
en un archivo de prueba aparte). Compila con
`g++ src/main.cpp src/reproductor.cpp -o sonora` y ejecuta con
`./sonora`.

La salida esperada es:

```
Excelente
Regular
Calificacion invalida
```

<details>
<summary>🔓 Ver solución</summary>

```cpp
std::string interpretar_calificacion(int calificacion_redondeada) {
    switch (calificacion_redondeada) {
        case 5:
            return "Excelente";
        case 4:
            return "Buena";
        case 3:
            return "Regular";
        case 2:
            return "Baja";
        case 1:
            return "Muy baja";
        default:
            return "Calificacion invalida";
    }
}
```

</details>

#### Intermedio

📂 `src/reproductor.h` y `src/reproductor.cpp`

Agrega una función `redondear_calificacion(double calificacion)` que
retorne la calificación redondeada al entero más cercano usando
`static_cast<int>(calificacion + 0.5)`, y combínala con
`interpretar_calificacion` para clasificar una calificación con
decimales.

```cpp
double calificacion_gota_fria = 4.6;
double calificacion_rio = 3.8;

std::cout << interpretar_calificacion(redondear_calificacion(calificacion_gota_fria)) << "\n";
std::cout << interpretar_calificacion(redondear_calificacion(calificacion_rio)) << "\n";
```

Agrega esas líneas de prueba dentro de `main()` (de forma temporal, o
en un archivo de prueba aparte). Compila con
`g++ src/main.cpp src/reproductor.cpp -o sonora` y ejecuta con
`./sonora`.

La salida esperada es:

```
Excelente
Buena
```

<summary>🔓 Ver solución</summary>

```cpp
// En reproductor.h:
/**
 * Redondea una calificacion con decimales al entero mas cercano.
 *
 * @param calificacion Calificacion original (0.0 a 5.0).
 * @return Calificacion redondeada al entero mas cercano.
 */
int redondear_calificacion(double calificacion);

// En reproductor.cpp:
int redondear_calificacion(double calificacion) {
    return static_cast<int>(calificacion + 0.5);
}
```


#### Avanzado

📂 `src/main.cpp`

Con `interpretar_calificacion` ya implementada, descomenta el bloque de
`case 5:` en el menú de `main.cpp`:

```cpp
case 5: {
    std::cout << "Ingresa una calificacion entera de 1 a 5: ";
    int calificacion_ingresada = 0;
    std::cin >> calificacion_ingresada;
    std::cout << interpretar_calificacion(calificacion_ingresada) << "\n";
    break;
}
```

Compila con `g++ src/main.cpp src/reproductor.cpp -o sonora` y ejecuta
con `./sonora`.

La salida esperada al elegir la opción 5 e ingresar `4` es:

```
Ingresa una calificacion entera de 1 a 5: Buena
```

<details>
<summary>🔓 Ver solución</summary>

```cpp
case 5: {
    std::cout << "Ingresa una calificacion entera de 1 a 5: ";
    int calificacion_ingresada = 0;
    std::cin >> calificacion_ingresada;
    std::cout << interpretar_calificacion(calificacion_ingresada) << "\n";
    break;
}
```

Las llaves adicionales `{ }` dentro del `case` son necesarias porque se
declara una variable (`calificacion_ingresada`) dentro de un `case` que
no es el último. Sin ellas, el compilador no sabe hasta dónde llega el
alcance de esa variable frente a los demás `case`.

</details>

#### Reto

Extiende `interpretar_calificacion` para que, además del número, el
`switch` distinga entre calificaciones agrupadas: por ejemplo, que
`case 5` y `case 4` compartan intencionalmente el mismo texto
`"Recomendada"` dejando que el primero caiga al segundo sin `break`, de
forma deliberada. Documenta con un comentario que ese fall-through es
intencional.

<details>
<summary>🧭 Pistas</summary>

- Elimina el `break` entre `case 5` y `case 4` para que el primero caiga
  en el segundo a propósito.
- Escribe el mismo `return` que usarías en `case 4`, pero dentro de
  `case 5` no repitas el texto: deja que la ejecución caiga sola.
- Agrega un comentario justo antes de `case 5` explicando que la
  ausencia de `break` ahí es intencional, para que quien lea el código
  no lo confunda con el error de esta sección.

</details>

Cuando termines tu solución, compílala con
`g++ src/main.cpp src/reproductor.cpp -o sonora` y ejecuta con
`./sonora`.

### Cuándo usar cada estructura de decisión

Ya viste las cuatro formas de decidir de esta sección y de la sección
5: `if` simple, `if` anidado, cadena de `else if` y `switch`. Antes de
seguir, repasemos cuál usar en cada caso.

<img src="img/arbol_condicionales.svg" alt="Árbol de decisión para elegir entre if simple, if anidado, cadena de else if y switch" width="485">

Las tres primeras preguntas son siempre las mismas: cuántos caminos
tiene la decisión, si uno depende de otro ya cumplido y, cuando hay
varias categorías mutuamente excluyentes, si se comparan rangos o
valores exactos. Esa última distinción es la que separa `else if` de
`switch`: `clasificar_por_reproducciones` compara `reproducciones`
contra umbrales (`>= 1000000`, `>= 100000`...), mientras que
`interpretar_calificacion` compara `calificacion_redondeada` contra
valores puntuales (`5`, `4`, `3`...). Un `switch` no puede evaluar
`calificacion_redondeada >= 4`, solo igualdad exacta contra cada
`case`, así que en cuanto la decisión necesita un rango, la opción deja
de ser `switch`.

---

## 8. Cierra el menú de Sonora

Con los ejercicios de las secciones 4, 5, 6 y 7, ya
descomentaste `case 2`, `case 3`, `case 4` y `case 5`. `src/main.cpp`
y el menú es  funcional.

### Ejercicios

🔧 **Consejo de entorno:** compila con
`g++ src/main.cpp src/reproductor.cpp -o sonora` y ejecuta con
`./sonora`.

#### Inducción al error

Al descomentar el bloque de `case 4:`, un estudiante quita el `//` de
todas las líneas del cuerpo, pero se le olvida quitarlo de la primera
línea, la del propio `case 4:`:

```cpp
case 1:
    for (Cancion& cancion : catalogo) {
        mostrar_cancion(cancion);
    }
    break;
// case 4:
    for (Cancion& cancion : catalogo) {
        bool recomendable = es_recomendable(cancion.reproducciones, cancion.calificacion);
        std::cout << cancion.titulo << ": "
                   << (recomendable ? "Recomendable" : "No recomendable")
                   << "\n";
    }
    break;
```

Si quieres comprobarlo tú mismo, reproduce este descuido en tu propio
`main.cpp`, compila con
`g++ src/main.cpp src/reproductor.cpp -o sonora` y ejecuta con
`./sonora`.

El programa compila sin ningún error y corre sin fallar. Al elegir la
opción 4, en cambio, el menú responde `"Opcion invalida."` en lugar de
mostrar las canciones recomendables. Como la línea `case 4:` sigue
comentada, ese `case` nunca llegó a existir para el compilador. Todo su
cuerpo quedó como código muerto justo después del `break;` de `case
1:`, inalcanzable, y la opción 4 cae directo en el `default`.
Descomentar un bloque significa quitar el `//` de cada línea del
bloque, sin excepción, incluida la primera.

#### Básico

📂 `src/main.cpp`

Con los cuatro bloques descomentados en las secciones anteriores,
ejecuta el programa completo y recorre las seis opciones del menú en
orden, de la 1 a la 6. Verifica que el programa no se cierra hasta que
eliges la opción 6, y que cada opción llama exactamente a la función
que le corresponde.

```bash
g++ src/main.cpp src/reproductor.cpp -o sonora
./sonora
```

<details>
<summary>🔓 Ver solución</summary>

Con los cuatro `case` descomentados según las secciones 4, 5, 6 y 7,
elegir `1` seguido de `6` produce:

```
=== Sonora ===
1. Mostrar catalogo
2. Registrar una reproduccion
3. Clasificar una cancion por reproducciones
4. Ver si una cancion es recomendable
5. Interpretar una calificacion (1 a 5)
6. Salir
Elige una opcion: La Gota Fria - Carlos Vives (Vallenato, 1250000 reproducciones)
La Rebelion - Joe Arroyo (Salsa, 82000 reproducciones)
Rio - Bomba Estereo (Electronica, 15300 reproducciones)

=== Sonora ===
1. Mostrar catalogo
2. Registrar una reproduccion
3. Clasificar una cancion por reproducciones
4. Ver si una cancion es recomendable
5. Interpretar una calificacion (1 a 5)
6. Salir
Elige una opcion: Hasta pronto.
```

</details>

#### Intermedio

📂 `src/main.cpp`

Agrega una opción `7. Mostrar solo canciones virales` que recorra
`catalogo` y solo imprima (con `mostrar_cancion`) las canciones donde
`clasificar_por_reproducciones` retorne `"Viral"`. Ajusta el texto del
menú y el `default` para que `7` sea una opción válida.

Compila con `g++ src/main.cpp src/reproductor.cpp -o sonora` y ejecuta
con `./sonora`.

<details>
<summary>🔓 Ver solución</summary>

```cpp
case 7:
    for (Cancion& cancion : catalogo) {
        if (clasificar_por_reproducciones(cancion.reproducciones) == "Viral") {
            mostrar_cancion(cancion);
        }
    }
    break;
```

Con el catálogo de ejemplo, esta opción imprime solo `La Gota Fria`, la
única con 1 250 000 reproducciones.

</details>

#### Avanzado

📂 `src/main.cpp`

Agrega una validación. Si el usuario ingresa una opción que no es un
número entre 1 y 7, incluyendo texto, el programa debe mostrar
`"Opcion invalida."` sin cerrarse, y volver a mostrar el menú. Verifica
que el `default` del `switch` ya cubre los números fuera de rango; la
parte nueva es decidir qué pasa si `std::cin >> opcion` falla porque el
usuario escribió texto en lugar de un número.

> Si `std::cin >> opcion` no logra leer un entero, `opcion` queda con
> un valor indefinido, y `std::cin` entra en un estado de error que
> afecta las lecturas siguientes. Revisar ese estado con
> `std::cin.fail()` y usar `std::cin.clear()` junto con
> `std::cin.ignore(...)` para descartar la entrada inválida es un
> patrón que vas a necesitar en menús con entrada de teclado. Por
> ahora, basta con que reconozcas el problema, sin resolverlo a fondo
> todavía.

Compila con `g++ src/main.cpp src/reproductor.cpp -o sonora` y ejecuta
con `./sonora`.

<details>
<summary>🔓 Ver solución</summary>

```cpp
int opcion = 0;
std::cin >> opcion;

if (std::cin.fail()) {
    std::cin.clear();
    std::cin.ignore(1000, '\n');
    std::cout << "Opcion invalida.\n";
    continue;
}
```

`continue` salta directamente a la siguiente vuelta del `while`, sin
llegar al `switch`, cuando la entrada no fue un número válido.

</details>

#### Reto

El catálogo de Sonora hoy vive como un `std::vector<Cancion>` creado
una sola vez al inicio de `main()`, con tres canciones fijas. Diseña
una opción de menú que agregue una canción nueva al catálogo, pidiendo
cada campo por teclado (`std::cin` para texto y números). Vas a
necesitar `std::getline(std::cin, variable)` para leer texto con
espacios, que todavía no has usado en el curso. Investígalo antes de
intentarlo.

<details>
<summary>🧭 Pistas</summary>

- `std::getline(std::cin, variable)` lee una línea completa de texto,
  incluidos los espacios, algo que `std::cin >> variable` no hace con
  nombres compuestos como "Carlos Vives".
- Antes de leer el primer campo de texto con `std::getline`, tienes que
  descartar el salto de línea que quedó pendiente de la lectura
  anterior con `std::cin >> opcion`. Investiga `std::cin.ignore()`.
- Construye el struct `Cancion` campo por campo y usa
  `catalogo.push_back(...)` para agregarlo al final del vector.

</details>

Cuando termines tu solución, compílala con
`g++ src/main.cpp src/reproductor.cpp -o sonora` y ejecuta con
`./sonora`.

---

## Referencias

- **cppreference.com, sección `switch`**: referencia técnica completa
  de la sentencia, incluidas sus reglas de tipo:
  [https://en.cppreference.com/w/cpp/language/switch](https://en.cppreference.com/w/cpp/language/switch)
- **cppreference.com, referencias**: documentación formal del paso por
  referencia en C++:
  [https://en.cppreference.com/w/cpp/language/reference](https://en.cppreference.com/w/cpp/language/reference)
- **GCC / g++, documentación de opciones del compilador**:
  [https://gcc.gnu.org/onlinedocs/](https://gcc.gnu.org/onlinedocs/)
