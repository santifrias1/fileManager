# Mini File Manager --- Documentación del proyecto

**Proyecto:** Mini File Manager\
**Lenguaje:** C++\
**Estándar:** C++17\
**Interfaz:** ncurses\
**Sistema de archivos:** `std::filesystem`\
**Build system:** CMake\
**Última versión documentada:** v0.7.0\
**Estado:** en desarrollo

------------------------------------------------------------------------

## 1. Descripción general

Mini File Manager es un administrador de archivos para terminal
desarrollado en C++. Nació como un ejercicio práctico para trabajar con
el sistema de archivos mediante `std::filesystem` y evolucionó hacia una
interfaz interactiva de terminal construida con `ncurses`.

El objetivo es desarrollar progresivamente un explorador de archivos que
permita navegar por directorios y realizar operaciones habituales desde
una interfaz de texto.

La versión v0.7.0 incorpora operaciones interactivas de creación,
renombrado y eliminación, además de diálogos para solicitar nombres,
confirmar acciones e informar resultados.

## 2. Objetivos del proyecto

-   Practicar C++ moderno y programación orientada a objetos.
-   Trabajar con rutas, archivos y directorios mediante
    `std::filesystem`.
-   Separar la lógica del sistema de archivos de la interfaz.
-   Construir una interfaz de terminal interactiva con `ncurses`.
-   Incorporar operaciones de forma incremental y verificable.
-   Mantener un historial de versiones y documentación técnica.
-   Mejorar progresivamente la portabilidad y el manejo de errores.

## 3. Tecnologías y dependencias

  Tecnología          Uso
  ------------------- ------------------------------------------------
  C++17               Lenguaje y estándar del proyecto
  `std::filesystem`   Rutas y operaciones sobre archivos/directorios
  `ncurses`           Interfaz de terminal
  CMake               Configuración y compilación
  Git                 Control de versiones
  GitHub              Repositorio remoto y releases

Dependencias conocidas: compilador compatible con C++17, CMake y
biblioteca `ncurses`. La documentación actual describe un entorno
Unix-like. El soporte para Windows continúa siendo una mejora pendiente;
no debe considerarse implementado.

## 4. Arquitectura general

El proyecto separa, conceptualmente, la gestión del sistema de archivos
y la presentación en terminal.

### `FileManager`

Responsable de las operaciones sobre el sistema de archivos. Utiliza
`std::filesystem` y mantiene la ruta de trabajo actual (`currentPath`).

Entre las operaciones que forman parte del proyecto se encuentran:

-   Navegación y consulta del contenido de directorios.
-   Creación de archivos.
-   Creación de directorios.
-   Renombrado.
-   Eliminación.
-   Operaciones de copia y movimiento previstas para versiones
    posteriores.

Las operaciones interactivas incorporadas en v0.7.0 devuelven un
resultado booleano para que la interfaz pueda distinguir entre éxito y
fallo. La eliminación captura `std::filesystem::filesystem_error` y
devuelve `false` en caso de error, evitando que una excepción no
controlada cierre el proceso.

### `UI`

Responsable de la interfaz `ncurses`:

-   Inicializa y finaliza el modo de pantalla.
-   Presenta la ruta y el contenido del directorio.
-   Gestiona la selección y el desplazamiento de la lista.
-   Muestra información del elemento seleccionado.
-   Lee las teclas de navegación y operación.
-   Presenta diálogos para pedir texto, mostrar mensajes y confirmar
    eliminaciones.

La interfaz utiliza el `FileManager` para ejecutar las operaciones; la
lógica del sistema de archivos no debería depender de la presentación
visual.

### `main.cpp`

Punto de entrada de la aplicación. Crea los objetos necesarios y pone en
marcha la interfaz.

> La estructura exacta de archivos puede variar según el estado local
> del repositorio. La separación funcional descrita aquí corresponde al
> diseño trabajado hasta v0.7.0.

## 5. Evolución del proyecto

### v0.1.0 --- Base inicial

Primera versión del ejercicio de gestión de archivos. Se estableció la
base de la clase encargada de trabajar con el sistema de archivos.

### v0.2.0 --- Navegación

Se incorporó la navegación entre directorios.

### v0.3.0 --- Manejo de rutas

Se mejoró el manejo de rutas, incluyendo rutas expresadas con `~` para
representar el directorio personal.

### v0.4.0 --- Operaciones de archivos y directorios

Se amplió el conjunto de operaciones disponibles sobre archivos y
directorios.

### v0.5.0 --- Interfaz de comandos

Se avanzó hacia una interfaz de comandos de estilo terminal.

### v0.5.1 --- Comandos auxiliares

Se incorporaron comandos como ayuda, limpieza de pantalla, árbol de
directorios e información.

### v0.6.0 --- Interfaz ncurses

Se introdujo la interfaz gráfica de terminal mediante `ncurses`,
reemplazando la interacción exclusivamente basada en comandos por una
navegación visual e interactiva.

### v0.6.4 --- Información del elemento seleccionado

Se agregó un panel de información del elemento seleccionado, con nombre,
tipo (archivo o directorio) y tamaño cuando corresponde.

### v0.6.5 --- Colores y compatibilidad visual

Se mejoró la presentación mediante colores. Para evitar problemas de
representación en distintas terminales, se adoptaron identificadores
ASCII como `[DIR]` y `[FILE]` en lugar de depender de iconos Unicode.

### v0.6.6 --- Desplazamiento de la lista

Se incorporó un mecanismo de scroll/viewport para recorrer directorios
con más elementos de los que caben en pantalla.

### v0.7.0 --- Operaciones interactivas

Se incorporaron operaciones habituales desde la interfaz:

-   Crear archivos con `N`.
-   Crear directorios con `D`.
-   Renombrar el elemento seleccionado con `R`.
-   Eliminar el elemento seleccionado con `Delete`/`Supr`.
-   Confirmar la eliminación antes de ejecutarla.
-   Cancelar diálogos de entrada con `ESC`.
-   Evitar nombres duplicados al crear archivos o directorios.
-   Eliminar archivos y directorios vacíos.
-   Impedir la eliminación de directorios no vacíos mediante
    `std::filesystem::remove`.
-   Manejar errores de `std::filesystem` durante la eliminación para que
    un fallo no termine la aplicación.

La eliminación de directorios no es recursiva: no se utiliza
`remove_all()`. Si el directorio contiene elementos, la operación falla
y la aplicación informa el resultado sin cerrarse.

## 6. Funcionalidades disponibles en v0.7.0

  Funcionalidad                                   Estado
  ----------------------------------------------- --------------
  Explorar directorios                            Implementada
  Navegar por el sistema de archivos              Implementada
  Abrir directorios con `Enter`                   Implementada
  Volver al directorio padre con `Backspace`      Implementada
  Identificar archivos y directorios              Implementada
  Mostrar información del elemento seleccionado   Implementada
  Mostrar tamaño                                  Implementada
  Interfaz coloreada                              Implementada
  Scroll de la lista                              Implementada
  Crear archivos desde la interfaz                Implementada
  Crear directorios desde la interfaz             Implementada
  Renombrar archivos y directorios                Implementada
  Eliminar archivos                               Implementada
  Eliminar directorios vacíos                     Implementada
  Rechazar eliminación de directorios no vacíos   Implementada
  Evitar nombres duplicados al crear              Implementada
  Diálogos de entrada, mensaje y confirmación     Implementada
  Manejo de errores de eliminación                Implementado
  Copiar archivos/directorios desde la interfaz   Pendiente
  Mover archivos/directorios desde la interfaz    Pendiente
  Búsqueda de archivos                            Pendiente
  Paneles múltiples                               Pendiente
  Soporte completo para Windows                   Pendiente

## 7. Controles de la interfaz

  Tecla               Acción
  ------------------- -------------------------------------------------
  `UP` / `DOWN`       Seleccionar un elemento
  `ENTER`             Abrir un directorio
  `BACKSPACE`         Volver al directorio padre
  `N`                 Crear un archivo
  `D`                 Crear un directorio
  `R`                 Renombrar el elemento seleccionado
  `DELETE` / `SUPR`   Solicitar eliminación del elemento seleccionado
  `Q`                 Salir

En los diálogos de texto, `ENTER` confirma y `ESC` cancela. En el
diálogo de eliminación, `Y` confirma y `N` cancela.

La tecla `DELETE` se representa en el código con la constante `KEY_DC`
de ncurses. El comportamiento concreto de las teclas puede depender de
la terminal y su configuración.

## 8. Compilación y ejecución

Desde la raíz del repositorio:

``` fish
mkdir -p build
cd build
cmake ..
cmake --build .
./MiniFileManager
```

Si el directorio `build` ya existe, no es necesario crearlo nuevamente.
Para volver a compilar después de modificar el código:

``` fish
cmake --build .
```

## 9. Estructura del repositorio

Estructura principal documentada:

``` text
MiniFileManager/
├── docs/
│   ├── DOCUMENTACION.md
│   └── FLUJO_DE_TRABAJO.md
├── src/
│   ├── main.cpp
│   ├── FileManager.cpp
│   ├── FileManager.hpp
│   ├── UI.cpp
│   └── UI.hpp
├── CMakeLists.txt
├── .gitignore
├── LICENSE
└── README.md
```

`build/` contiene archivos generados durante la compilación y no debería
versionarse. La estructura puede ajustarse si el repositorio local
contiene otros archivos o carpetas.

## 10. Criterios para futuras versiones

Antes de considerar terminada una versión:

1.  Implementar una funcionalidad acotada.
2.  Compilar el proyecto desde `build/`.
3.  Probar el camino exitoso y los casos de error.
4.  Comprobar cancelaciones y entradas inválidas cuando corresponda.
5.  Revisar que los errores no cierren inesperadamente la aplicación.
6.  Actualizar `README.md` y esta documentación.
7.  Revisar `git diff` antes de confirmar los cambios.
8.  Crear un commit descriptivo.
9.  Crear un tag cuando se cierre una versión.
10. Subir commit y tag al remoto correspondiente.

## 11. Roadmap

Orden tentativo, sujeto a decisiones futuras:

### v0.8.x --- Copiar y mover

-   Copiar archivos.
-   Mover archivos.
-   Elegir o introducir un destino.
-   Comprobar si el destino existe.
-   Definir el comportamiento ante conflictos de nombres.
-   Informar errores de permisos, rutas inválidas y operaciones
    fallidas.

### Versiones posteriores

-   Copiar y mover directorios, contemplando subdirectorios y archivos
    internos.
-   Búsqueda de archivos y directorios.
-   Mejoras de navegación.
-   Visualización ampliada de metadatos.
-   Paneles múltiples.
-   Mejoras de portabilidad y soporte para Windows.
-   Más operaciones y opciones de configuración.

No se consideran implementadas las tareas del roadmap hasta que estén
desarrolladas, probadas y documentadas en una versión.

## 12. Decisiones y precauciones técnicas

-   La eliminación de directorios debe seguir siendo no recursiva salvo
    que se diseñe explícitamente una operación diferente con
    confirmación clara.
-   Las excepciones de `std::filesystem` deben manejarse en el nivel
    adecuado para evitar terminaciones inesperadas.
-   La interfaz debe informar el resultado real de las operaciones del
    backend.
-   Las operaciones que puedan sobrescribir datos deben comprobar
    conflictos y solicitar confirmación cuando corresponda.
-   Conviene mantener la lógica de filesystem separada de la lógica de
    `ncurses`.
-   Evitar depender de caracteres Unicode para elementos esenciales de
    la interfaz cuando una alternativa ASCII sea suficiente.

## 13. Licencia

El proyecto incluye un archivo `LICENSE` con licencia BSD 3-Clause. Consultar
ese archivo para conocer los términos completos.
