# Anexo A: Manual de Usuario y de Compilación

Proyecto: **Reproductor de Música con Listas de Reproducción**  
Curso: **Algoritmos y Estructuras de Datos (CC0401) — UNMSM**

> **¿Cómo funciona el proyecto?**  
> El proyecto **no está separado en dos programas distintos sin relación**: toda la lógica de estructuras de datos (`ListaSimple`, `ListaDobleCircular`, `GestorReproduccion`) y el audio real (`miniaudio.h`) están programados en **C++**.  
> Ese mismo motor C++ se conecta a la **aplicación visual en Flutter** (`eda_music_player/`) mediante una librería puente (`eda_music_bridge.dll` en Windows o `libeda_music_bridge.so` en Linux). Adicionalmente, también se puede ejecutar una **versión en consola** (`reproductor.exe`) si solo se desea probar en terminal sin Flutter.

---

## 1. Requisitos del Sistema

### Para ejecutar la aplicación completa (Interfaz Flutter + Motor C++ con audio real)
1. **Compilador C++ (`g++` con C++17 / GCC 8 o superior):**
   * **Windows:** abre PowerShell y pega:
     ```powershell
     winget install BrechtSanders.WinLibs.POSIX.UCRT
     ```
   * **Linux (Ubuntu / Debian):**
     ```bash
     sudo apt update && sudo apt install g++ make
     ```
2. **Flutter SDK** (incluye Dart) instalado y en el `PATH`.
   * **Solo en Windows para app de escritorio (`-d windows`):** Visual Studio 2022 (o Build Tools) con la carga **"Desarrollo para el escritorio con C++"** (requisito propio de Flutter en Windows).
   * **En Linux (`-d linux`):** librerías GTK (`sudo apt install clang cmake ninja-build pkg-config libgtk-3-dev`).

> Después de instalar, cierra y abre una terminal nueva y comprueba con:
> ```bash
> g++ --version
> flutter --version
> ```

### Para ejecutar solo la versión en consola C++ (sin Flutter)
* Únicamente **`g++`** (no requiere Flutter ni Visual Studio).

---

## 2. Cómo Compilar y Ejecutar la App Visual (Flutter + C++) — Paso a Paso

Esta es la forma de abrir la **aplicación gráfica completa** (donde se ven las carátulas, se suben canciones MP3/FLAC/WAV y suena el audio real).

### Paso 01: Abrir una terminal en la carpeta raíz del proyecto
Entra a la carpeta `proyecto-algoritmos` (donde están `Makefile` y `biblioteca.csv`):
```bash
cd ruta/a/proyecto-algoritmos
```
*(En Windows puedes abrir la carpeta, hacer clic en la barra de arriba, escribir `powershell` y presionar **Enter**).*

---

### Paso 02: Compilar el motor C++ (puente FFI)
Este paso crea la librería nativa que conecta las listas de C++ con Flutter:

* **En Windows:** copia y pega:
  ```powershell
  mingw32-make bridge
  ```
  *(Si no tienes `mingw32-make`, pega esta línea directa con `g++`:)*
  ```powershell
  g++ -std=c++17 -Wall -Wextra -Wno-unused-parameter -DBRIDGE_EXPORTS bridge_ffi.cpp cancion.cpp lista_simple.cpp lista_doble_circular.cpp reproduccion.cpp motor_audio.cpp extractor_metadata.cpp -o eda_music_bridge.dll -shared -static-libgcc -static-libstdc++
  ```
  *Resultado:* se genera el archivo **`eda_music_bridge.dll`** en la carpeta raíz.

* **En Linux:** copia y pega:
  ```bash
  make bridge
  ```
  *Resultado:* se genera **`libeda_music_bridge.so`** (en Linux, `flutter run -d linux` también la compila automáticamente).

---

### Paso 03: Entrar a la carpeta de Flutter y descargar paquetes (solo la primera vez)
Copia y pega estos dos comandos uno tras otro:
```bash
cd eda_music_player
flutter pub get
```

---

### Paso 04: Abrir la aplicación gráfica
* **En Windows:**
  ```powershell
  flutter run -d windows
  ```
* **En Linux:**
  ```bash
  flutter run -d linux
  ```

*Resultado:* se abrirá la ventana del reproductor **EDA Music Player** conectada a tus estructuras C++ y a `biblioteca.csv`.

---

## 3. Alternativa: Compilar y Ejecutar en Consola (Solo Terminal) y Pruebas

Si solo quieres ejecutar el **menú de texto en consola** (sin abrir Flutter) o correr las **pruebas del curso**, hazlo desde la carpeta raíz `proyecto-algoritmos`:

### A) Menú en consola (`reproductor`)
* **Windows (doble clic o terminal):**
  ```powershell
  .\compilar.bat
  ```
  *(O con `Makefile`: `mingw32-make` y luego `.\reproductor.exe`).*
* **Linux:**
  ```bash
  make
  ./reproductor
  ```
* **Sin `make` (comando manual con `g++` en cualquier sistema):**
  ```bash
  g++ -std=c++17 -Wall -Wextra -Wno-unused-parameter main.cpp cancion.cpp lista_simple.cpp lista_doble_circular.cpp reproduccion.cpp ui.cpp motor_audio.cpp extractor_metadata.cpp -o reproductor
  ```

### B) Pruebas automatizadas y Benchmark (`Makefile`)
*(En Windows cambia `make` por `mingw32-make`)*:

* `make test` — Ejecuta las **121 pruebas** de los TADs (`pruebas.cpp`).
* `make test-bridge` — Ejecuta las **86 pruebas** del puente FFI/JSON (`pruebas_bridge.cpp`).
* `make test-e1` — Ejecuta las **75 pruebas** de audio real, metadatos y `Cancion` extendido (`pruebas_estudiante1.cpp`).
* `make test-all` — Ejecuta las tres suites de pruebas juntas.
* `make benchmark` — Ejecuta `benchmark.cpp` y genera `resultados_benchmark.csv`.
* `make clean` — Limpia todos los archivos `.o`, `.exe`, `.dll` y `.so` generados.

---

## 4. Manual de Usuario (Interfaz Visual Flutter)

En la parte inferior de la ventana siempre verás una barra flotante con **4 pestañas**: **`Suena`**, **`Biblioteca`**, **`Playlists`** e **`Historial`**.

### Pestaña 1: `Suena` (Reproductor Principal)
* Muestra la **carátula** de la canción actual, su título, artista y la píldora de estado de la `ListaDobleCircular` (nombre de playlist y número de nodo, por ejemplo `Nodo 1/5`).
* **Controles principales:**
  * **Play / Pausa:** inicia o pausa el audio real (`miniaudio.h`).
  * **Siguiente / Anterior:** avanza o retrocede en la lista circular.
  * **Barra de progreso:** arrastra para saltar a cualquier segundo (`seekTo`).
  * **Control de volumen:** ajusta el volumen entre `0%` y `100%`.
  * **Modo de repetición:** cambia entre `Repetir todas` (bucle circular), `Repetir una` y `Sin repetición`.
  * **Favorito (`☆`):** marca o desmarca la canción como favorita.

---

### Pestaña 2: `Biblioteca` (`ListaSimple` + `biblioteca.csv`)
* Muestra todas las canciones cargadas desde `biblioteca.csv`, su cantidad total y duración acumulada.
* **Buscador y filtros:** escribe en la barra superior para buscar por título, artista, género o ID, o toca las píldoras de género para filtrar.
* **Botón `+ Importar` (arriba a la derecha):** abre un panel con dos pestañas:
  1. **`Archivo Audio`:** ingresa la ruta de un archivo `.mp3`, `.flac` o `.wav` de tu PC; el motor C++ extrae automáticamente título, artista, duración y carátula embebida, lo agrega a `ListaSimple` y lo guarda en `biblioteca.csv`.
  2. **`Manual TAD`:** permite registrar una canción escribiendo manualmente ID, título, artista, duración y género.
* **Botón de documento (CSV):** permite exportar o importar canciones mediante texto CSV.
* **En cada canción:**
  * Tocar la tarjeta la **reproduce al instante**.
  * Botón **`+`**: abre la ventana para insertarla en una playlist (**Al inicio**, **Al final** o **En una posición**).
  * Botón **`•••`**: permite reproducir, insertar en playlist, inspeccionar los campos del nodo TAD o **eliminar de la biblioteca por ID**.

---

### Pestaña 3: `Playlists` (`ListaDobleCircular` — hasta 20 playlists)
* **Botón `+ Crear`:** crea una nueva playlist circular con nombre único.
* **Botón de fusión (icono de unir):** fusiona dos playlists (`GestorReproduccion::fusionarListas`), con opción de vaciar o conservar la secundaria.
* **Botón de importar CSV:** crea una nueva playlist a partir de un archivo CSV.
* **Dentro de la playlist activa:**
  * Tocar cualquier canción la reproduce desde ese nodo.
  * Botones para **renombrar**, **eliminar playlist**, **exportar CSV**, **mover una canción de posición**, **quitar canciones** (inicio, final o posición) y aplicar **Shuffle (Fisher-Yates)**.

---

### Pestaña 4: `Historial` (`ListaSimple` en orden LIFO)
* Registra automáticamente cada canción reproducida colocando **la más reciente arriba** (`agregarAlInicio`).
* Muestra la cantidad de reproducciones y el tiempo acumulado.
* **Botón `Limpiar`:** vacía todo el historial (`ListaSimple::limpiar`).

---

### Ejemplo rápido de uso (de principio a fin)
1. **Abre la app:** sigue los Pasos `01` a `04` de la Sección 2.
2. **Sube una canción:** ve a la pestaña **`Biblioteca`** → toca **`+ Importar`** → pestaña **`Archivo Audio`** → coloca la ruta de un archivo `.mp3` o `.wav` y guarda (queda persistido en `biblioteca.csv`).
3. **Crea tu playlist:** ve a la pestaña **`Playlists`** → toca **`+ Crear`** → escribe `Favoritas` → vuelve a **`Biblioteca`**, toca **`+`** en tus canciones favoritas e insértalas en `Favoritas`.
4. **Mezcla y reproduce:** en **`Playlists`**, toca **Shuffle (Fisher-Yates)** y luego toca una canción para pasar a la pestaña **`Suena`**, donde puedes usar **Play/Pausa**, **Siguiente**, **Anterior**, **Volumen** y **Modo de repetición**.
5. **Revisa el historial:** abre la pestaña **`Historial`** para ver el orden inverso (LIFO) de las canciones que escuchaste y cierra la ventana al terminar.

---

### Resumen de menús de la versión en consola (opcional)
Si ejecutaste `.\reproductor.exe` / `./reproductor`, el menú principal en texto ofrece las mismas operaciones divididas en 4 submenús numéricos:
* `[1] Biblioteca de Canciones`: ver, agregar, eliminar por ID y guardar en `biblioteca.csv`.
* `[2] Gestionar Playlists`: crear, renombrar, eliminar, elegir activa, fusionar, ver duración, guardar/cargar CSV.
* `[3] Editar Playlist Activa`: ver, insertar (inicio/final/posición), quitar (inicio/final/posición), mover y Shuffle Fisher-Yates.
* `[4] Reproductor e Historial`: reproducir actual, siguiente, anterior, cambiar modo de repetición, ver playlist y ver historial LIFO.
* `[0] Salir`.

---

## 5. Solución de Problemas Comunes

### Problema 1: Error `No se encontró eda_music_bridge.dll` (o `.so`) al abrir Flutter
* **Causa:** Intentaste ejecutar `flutter run` sin haber compilado antes el motor C++.
* **Solución:** regresa a la carpeta raíz (`cd ..`), ejecuta `mingw32-make bridge` (Windows) o `make bridge` (Linux) y vuelve a ejecutar `flutter run`.

### Problema 2: `"g++" no se reconoce` o `"make" no se reconoce` (en Windows)
* **Causa:** Falta instalar `g++`, no reiniciaste la terminal tras instalarlo, o escribiste `make` en lugar de `mingw32-make`.
* **Solución:** instala con `winget install BrechtSanders.WinLibs.POSIX.UCRT`, cierra y abre una nueva terminal, y usa `mingw32-make` (o el comando directo de `g++` del Paso 02).

### Problema 3: Error de Visual Studio al ejecutar `flutter run -d windows`
* **Causa:** Flutter Desktop en Windows requiere Visual Studio con la carga de trabajo de C++ (no usa MinGW para el contenedor de la ventana).
* **Solución:** ejecuta `flutter doctor` para confirmar qué componente falta e instala **Visual Studio 2022 Community / Build Tools** marcando **"Desarrollo para el escritorio con C++"**; o ejecuta en Linux con `flutter run -d linux`.

### Problema 4: No aparecen las canciones de `biblioteca.csv`
* **Causa:** El programa se ejecutó desde una carpeta distinta a `proyecto-algoritmos` o `eda_music_player`.
* **Solución:** asegúrate de correr `flutter run` dentro de `proyecto-algoritmos/eda_music_player` (busca `../biblioteca.csv`) o `.\reproductor.exe` dentro de `proyecto-algoritmos/`.
