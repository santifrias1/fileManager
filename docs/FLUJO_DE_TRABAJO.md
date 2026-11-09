# Flujo de trabajo --- Mini File Manager

Este documento define un procedimiento recomendado para desarrollar,
probar, documentar y publicar cambios del proyecto Mini File Manager con
Git y GitHub.

Los comandos de terminal están escritos para **Fish**. Los bloques de
compilación de CMake son independientes del shell en la mayoría de los
casos.

------------------------------------------------------------------------

## 1. Conceptos básicos

-   **Working tree:** archivos locales modificados.
-   **Commit:** registro de un conjunto de cambios.
-   **Branch:** línea de desarrollo.
-   **Remote:** repositorio remoto, por ejemplo GitHub.
-   **Tag:** referencia fija a un commit, utilizada para identificar una
    versión.
-   **Release:** publicación de GitHub asociada normalmente a un tag.

No hace falta crear un tag por cada commit. Los commits registran
cambios; los tags identifican versiones consideradas estables.

## 2. Antes de empezar a trabajar

Entrar en la carpeta del proyecto y comprobar el estado:

``` fish
cd ~/ruta/a/MiniFileManager
git status
git branch --show-current
git remote -v
```

Comprobar que se está trabajando en la rama esperada y que `origin`
apunta al repositorio correcto.

Si hay cambios locales sin guardar, revisarlos antes de cambiar de rama
o actualizar el repositorio.

## 3. Desarrollo de una funcionalidad

Para una modificación pequeña se puede trabajar directamente en la rama
principal si ese es el esquema elegido. Para cambios más grandes,
conviene crear una rama:

``` fish
git switch -c feature/nombre-de-la-funcionalidad
```

Ejemplos:

``` text
feature/copy-files
feature/move-files
feature/file-search
fix/delete-error-handling
docs/update-documentation
```

Implementar una funcionalidad por vez. Evitar mezclar cambios no
relacionados en el mismo commit.

## 4. Compilar y probar

Desde la raíz del proyecto:

``` fish
cmake -S . -B build
cmake --build build
```

En Linux, si el ejecutable se genera en `build/`:

``` fish
./build/MiniFileManager
```

En Windows, el comando para ejecutar y la ubicación del binario
dependerán del generador de CMake y de la configuración utilizada. La
compilación y las pruebas en Windows deben agregarse al flujo cuando esa
plataforma esté configurada.

Probar tanto el funcionamiento esperado como los casos de error. Para
una operación de eliminación, por ejemplo:

-   Eliminar un archivo.
-   Eliminar un directorio vacío.
-   Intentar eliminar un directorio no vacío.
-   Cancelar la confirmación.
-   Comprobar que un error no cierre la aplicación.

No publicar una versión si el proyecto no compila o si una operación
puede provocar pérdida de datos no prevista.

## 5. Revisar los cambios

Antes de preparar el commit:

``` fish
git status
git diff
```

Para revisar también los archivos preparados:

``` fish
git diff --cached
```

Comprobar que no se estén agregando archivos generados, ejecutables,
carpetas de compilación, datos personales o archivos temporales.

La carpeta `build/` debe estar excluida mediante `.gitignore`.

## 6. Preparar y crear un commit

Agregar todos los cambios intencionales:

``` fish
git add .
```

O agregar archivos puntuales:

``` fish
git add README.md docs/DOCUMENTACION.md docs/FLUJO_DE_TRABAJO.md
```

Revisar lo que se va a confirmar:

``` fish
git diff --cached
```

Crear un commit con un mensaje breve y descriptivo:

``` fish
git commit -m "feat: add interactive file operations"
```

### Convención recomendada

  --------------------------------------------------------------------------------------------
  Prefijo                 Uso                     Ejemplo
  ----------------------- ----------------------- --------------------------------------------
  `feat:`                 Funcionalidad nueva     `feat: add file creation`

  `fix:`                  Corrección              `fix: handle filesystem deletion errors`

  `docs:`                 Documentación           `docs: update v0.7.0 documentation`

  `refactor:`             Reorganización interna  `refactor: separate filesystem operations`

  `test:`                 Pruebas                 `test: add deletion operation checks`

  `build:`                Compilación y           `build: update CMake configuration`
                          dependencias            
  --------------------------------------------------------------------------------------------

Un commit debe representar una unidad lógica. Si se modifican varias
operaciones que forman parte de una misma funcionalidad, se puede usar
un mensaje general y claro.

## 7. Publicar commits en GitHub

Comprobar el remoto:

``` fish
git remote -v
```

Subir la rama actual:

``` fish
git push
```

Si es la primera publicación de una rama nueva:

``` fish
git push -u origin feature/nombre-de-la-funcionalidad
```

Si se trabajó en una rama de funcionalidad, abrir un Pull Request en
GitHub para integrarla a la rama principal. Si se trabaja directamente
en `main`, el push actualiza esa rama.

## 8. Cerrar una versión

Una versión se cierra cuando:

-   Las funcionalidades previstas están implementadas.
-   El proyecto compila.
-   Se probaron los casos principales y los errores relevantes.
-   Se probó en Linux y Windows cuando corresponda; si una plataforma
    todavía no está soportada, se debe indicar expresamente.
-   `README.md` refleja las funcionalidades y controles reales.
-   `DOCUMENTACION.md` registra la evolución y las decisiones técnicas.
-   No quedan cambios accidentales o archivos de compilación preparados.

Verificar:

``` fish
git status
git log --oneline -5
```

Crear un tag anotado. Ejemplo:

``` fish
git tag -a v0.7.0 -m "Release v0.7.0"
```

Subir primero la rama si todavía no se publicó y luego el tag:

``` fish
git push
git push origin v0.7.0
```

Listar tags:

``` fish
git tag
```

### Publicar un GitHub Release

1.  Abrir el repositorio en GitHub.
2.  Ir a **Releases**.
3.  Elegir **Draft a new release**.
4.  Seleccionar el tag existente, por ejemplo `v0.7.0`.
5.  Escribir un título, por ejemplo `Mini File Manager v0.7.0`.
6.  Resumir las novedades y correcciones.
7.  Publicar el release.

El tag identifica el commit; el Release agrega una presentación y notas
de publicación.

## 9. Actualizar el proyecto local

Antes de comenzar una nueva sesión, si se trabaja con una rama
compartida:

``` fish
git switch main
git pull
```

Si se usa otra rama principal, reemplazar `main` por su nombre real.

No ejecutar `git pull` a ciegas si hay cambios locales sin confirmar.
Revisar primero `git status`.

## 10. Crear un repositorio nuevo y dejar de usar el remoto anterior

Hay dos acciones diferentes:

-   **Quitar o cambiar la conexión local con el repositorio anterior:**
    no borra el repositorio de GitHub ni el historial local.
-   **Eliminar el repositorio anterior de GitHub:** borra el repositorio
    remoto y debe hacerse desde la configuración de GitHub. Es una
    acción destructiva.

En general, si el objetivo es publicar el proyecto en otro repositorio,
no hace falta borrar el repositorio anterior. Basta con cambiar el
remoto local.

### Opción A --- Cambiar `origin` al repositorio nuevo (recomendado)

1.  Crear un repositorio vacío en GitHub. Si el proyecto ya tiene
    commits locales, conviene crearlo sin README, `.gitignore` ni
    licencia inicial para evitar historiales divergentes.
2.  Copiar la URL SSH del repositorio nuevo.
3.  Desde la carpeta local del proyecto, revisar el remoto actual:

``` fish
git remote -v
```

4.  Cambiar la URL de `origin`:

``` fish
git remote set-url origin git@github.com:USUARIO/NUEVO-REPOSITORIO.git
```

5.  Verificar:

``` fish
git remote -v
```

6.  Comprobar el nombre de la rama actual:

``` fish
git branch --show-current
```

7.  Si la rama se llama `main`, subirla:

``` fish
git push -u origin main
```

Si tiene otro nombre, usar ese nombre en el comando. Para publicar los
tags existentes:

``` fish
git push origin --tags
```

Esto conserva el historial local y publica los commits y tags en el
repositorio nuevo. El repositorio anterior de GitHub permanece intacto.

### Opción B --- Quitar el remoto anterior y agregar uno nuevo

``` fish
git remote remove origin
git remote add origin git@github.com:USUARIO/NUEVO-REPOSITORIO.git
git remote -v
```

Luego subir la rama principal y los tags:

``` fish
git push -u origin main
git push origin --tags
```

Usar el nombre real de la rama si no es `main`. La opción A es más
simple porque reemplaza la URL sin eliminar y recrear el remoto.

### Opción C --- Borrar el repositorio anterior de GitHub

Solo si realmente se quiere eliminar el repositorio remoto anterior:

1.  Entrar al repositorio anterior en GitHub.
2.  Abrir **Settings**.
3.  Ir a **General**.
4.  Buscar **Danger Zone**.
5.  Elegir **Delete this repository**.
6.  Leer las advertencias y confirmar siguiendo las instrucciones de
    GitHub.

La eliminación remota no es necesaria para publicar el proyecto en otro
repositorio. Antes de hacerlo, verificar que el nuevo repositorio
contiene todo lo que se desea conservar.

## 11. Empezar de cero sin conservar el historial (opcional)

Si se quiere subir el contenido como un proyecto nuevo, sin los commits
anteriores, se puede crear otro directorio, copiar los archivos fuente y
documentación (sin `build/` ni archivos generados), inicializar Git y
hacer un primer commit:

``` fish
git init
git branch -M main
git add .
git commit -m "Initial commit"
git remote add origin git@github.com:USUARIO/NUEVO-REPOSITORIO.git
git push -u origin main
```

Esta alternativa no conserva el historial anterior ni los tags. No
borrar la carpeta `.git` del proyecto original hasta verificar que el
nuevo repositorio quedó correctamente publicado.

## 12. Rutina resumida por cada cambio

``` fish
# 1. Verificar estado
git status

# 2. Configurar y compilar
cmake -S . -B build
cmake --build build

# 3. Ejecutar en Linux (si el binario se genera en build/)
./build/MiniFileManager

# 4. Revisar diferencias
git diff

# 5. Preparar cambios
git add .

# 6. Revisar lo preparado
git diff --cached

# 7. Crear commit
git commit -m "feat: describe the change"

# 8. Publicar
git push
```

Al cerrar una versión estable:

``` fish
git tag -a vX.Y.Z -m "Release vX.Y.Z"
git push origin vX.Y.Z
```

## 13. Reglas prácticas

-   No incluir `build/` ni ejecutables en los commits.
-   No hacer commits con código que no compila.
-   No crear tags de versiones que todavía están en desarrollo.
-   No usar `git push --force` como solución rutinaria.
-   Revisar siempre `git diff` antes de confirmar.
-   Mantener los mensajes de commit claros y consistentes.
-   Actualizar README y documentación cuando cambien las funcionalidades
    o los controles.
-   Diseñar teniendo en cuenta Linux y Windows, pero declarar como
    soportada una plataforma solo después de compilar y probar en ella.
-   Conservar una copia o verificar el nuevo repositorio antes de borrar
    un remoto anterior.
