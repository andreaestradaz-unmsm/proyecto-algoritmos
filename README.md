# Proyecto 2: Reproductor de Música con Listas de Reproducción

**Universidad Nacional Mayor de San Marcos (UNMSM)**  
**Facultad de Ingeniería de Sistemas e Informática — E.P. Ciencia de la Computación**  
**Curso:** Algoritmos y Estructuras de Datos (`CC0401`) · Semestre 2026-II  
**Docente:** Luis Ángel Guerra Grados (G2)

---

## 0. Requisitos: lo que necesitas tener instalado

> [!WARNING]
> **Sin un compilador de C++ el proyecto NO se puede ejecutar.**
> El código C++ no se ejecuta directamente: primero hay que *compilarlo* (convertirlo en un `.exe`). Para eso necesitas tener instalado **`g++`**. Si al compilar te sale `"g++" no se reconoce como un comando...`, es porque te falta instalarlo (ver tabla abajo).

| ¿Qué? | ¿Es obligatorio? | ¿Para qué sirve? |
| :--- | :--- | :--- |
| **g++** (compilador de C++, versión con C++17 / GCC 8 o superior) | ✅ **Sí, obligatorio** | Convierte el código en un programa ejecutable |
| `mingw32-make` / `make` | ⬜ Opcional | Solo si quieres compilar con el `Makefile` (viene incluido con g++ en Windows) |
| Librerías externas | ❌ **No se necesitan** | El proyecto solo usa la biblioteca estándar de C++ (`<string>`, `<iostream>`, `<fstream>`, `<random>`), que ya viene con el compilador |

> [!NOTE]
> No hace falta un `requirements.txt`: ese archivo es de Python (`pip`). En C++ no se descargan paquetes; basta con tener `g++`.

### Cómo instalar `g++` (una sola vez)

**Windows** — abre PowerShell y ejecuta:
```bash
winget install BrechtSanders.WinLibs.POSIX.UCRT
```

**Linux (Ubuntu/Debian):**
```bash
sudo apt install g++ make
```

**macOS:**
```bash
xcode-select --install
```

> [!IMPORTANT]
> Después de instalar, **cierra y vuelve a abrir la terminal** (y el editor, si lo tenías abierto). Luego comprueba que quedó instalado con:
> ```bash
> g++ --version
> ```
> Si aparece un texto con la versión (por ejemplo `g++.exe (MinGW-W64 ...) 16.2.0`), ya está listo.

---

## Cómo correr el proyecto (paso a paso)

**Paso 1 — Descargar el proyecto** (clonarlo desde el repositorio o copiar la carpeta):
```bash
git clone <URL-del-repositorio>
cd proyecto-algoritmos
```

**Paso 2 — Abrir una terminal dentro de la carpeta del proyecto.**
En el explorador de Windows: entra a la carpeta, escribe `powershell` en la barra de direcciones y presiona Enter. (En VS Code / Antigravity: menú *Terminal → Nueva terminal*).

**Paso 3 — Compilar y ejecutar.** Elige **una** de estas opciones:

**Opción A — La más fácil (Windows):** doble clic en **`compilar.bat`**, o en la terminal:
```bash
.\compilar.bat
```
Compila y ejecuta el programa de una vez. Si falta `g++`, te avisa cómo instalarlo.

**Opción B — Con `g++` directamente (Windows, Linux o macOS):**
```bash
g++ -std=c++17 -Wall -Wextra -Wno-unused-parameter main.cpp cancion.cpp lista_simple.cpp lista_doble_circular.cpp reproduccion.cpp ui.cpp motor_audio.cpp extractor_metadata.cpp -o reproductor
```
Y luego para ejecutarlo:
```bash
.\reproductor.exe     # Windows
./reproductor         # Linux / macOS
```

**Opción C — Con el `Makefile` (opcional):**
```bash
mingw32-make          # Windows: compila
mingw32-make run      # Windows: compila y ejecuta
mingw32-make clean    # Windows: borra los archivos compilados

make                  # Linux / macOS / MSYS2 (mismo uso: make run, make clean)
```

**Pruebas y módulos finales:**
```bash
make test             # 121 pruebas de los TADs y la integración principal
make test-bridge      # 86 pruebas del puente FFI/JSON
make test-e1          # 69 pruebas de audio, metadatos y Cancion extendida
make test-all         # Ejecuta las tres suites anteriores
make bridge           # Compila libeda_music_bridge.so (Linux/macOS)
make benchmark        # Ejecuta el benchmark y genera resultados_benchmark.csv
```

**Resultado esperado:** en la consola debe aparecer la tabla **"BIBLIOTECA GENERAL DE CANCIONES"** con 5 canciones y su duración total.

### Problemas comunes

| Error | Causa | Solución |
| :--- | :--- | :--- |
| `"g++" no se reconoce como un comando` | No está instalado `g++` o no reiniciaste la terminal | Instálalo (ver arriba) y abre una terminal nueva |
| `"make" no se reconoce como un comando` | En Windows el comando se llama distinto | Usa `mingw32-make`, o usa `compilar.bat` |
| `undefined reference to ...` | Falta algún `.cpp` en el comando de compilación | Copia el comando completo de la Opción B (incluye los 8 archivos `.cpp`) |
| No aparecen tus canciones guardadas (sale la lista inicial de 5) | Ejecutaste el programa desde otra carpeta y no encontró `biblioteca.csv` | Ejecuta el programa estando dentro de la carpeta del proyecto |

---

## 1. Estado final del repositorio

El proyecto ya incluye la implementación completa de los TADs, la integración de consola, el motor de audio, la extracción de metadatos y el puente FFI/JSON:

| Módulo | Archivos principales | Estado |
| :--- | :--- | :--- |
| Canción y biblioteca simple | `cancion.h`, `cancion.cpp`, `lista_simple.h`, `lista_simple.cpp` | Implementado |
| Playlist circular | `lista_doble_circular.h`, `lista_doble_circular.cpp` | Implementado |
| Shuffle, movimientos e fusión | `reproduccion.h`, `reproduccion.cpp` | Implementado |
| Interfaz de consola | `ui.h`, `ui.cpp`, `main.cpp` | Implementado |
| Audio y metadatos | `motor_audio.h`, `motor_audio.cpp`, `extractor_metadata.h`, `extractor_metadata.cpp`, `miniaudio.h` | Implementado |
| Puente C++/Dart FFI | `bridge_ffi.h`, `bridge_ffi.cpp`, `CONTRATO_BRIDGE_FFI.md` | Implementado |
| Aplicación Flutter | `eda_music_player/` | Implementado |
| Pruebas | `pruebas.cpp`, `pruebas_bridge.cpp`, `pruebas_estudiante1.cpp` | Implementadas |
| Benchmark | `benchmark.cpp`, `resultados_benchmark.csv` | Implementado |

Los datos persistentes de ejemplo se encuentran en `biblioteca.csv`. No existen marcadores pendientes como `PON TU CÓDIGO AQUÍ` en los archivos finales.

---

## 2. Arquitectura de compilación

- `main.cpp` integra la biblioteca, las playlists, la interfaz y el reproductor.
- `motor_audio.cpp` usa `miniaudio.h` para reproducir archivos locales.
- `extractor_metadata.cpp` obtiene duración y metadatos básicos de WAV, MP3 y FLAC.
- `bridge_ffi.cpp` expone la API C usada por Flutter/Dart mediante `dart:ffi`.
- `Makefile` contiene targets independientes para la aplicación, biblioteca FFI, pruebas y benchmark.

Para limpiar todos los ejecutables y objetos generados:
```bash
make clean
```

---

## 3. Avisos rojos en el editor (`'crtdbg.h' file not found`)

Si el editor marca en rojo un `#include <string>` o `#include <iostream>` con el mensaje `'crtdbg.h' file not found`, **no es un error del código** (el proyecto compila bien con `g++`). Es el analizador del editor (clangd), que por defecto busca los headers de Visual Studio.

El archivo **`.clangd`** de la raíz del proyecto ya lo corrige indicándole que use los headers de MinGW (`g++`). Ese archivo **solo lo lee el editor**: no interviene al compilar ni al ejecutar, y si alguien no usa clangd simplemente se ignora. Solo tienes que:
1. Tener `g++` (MinGW) instalado y en el `PATH`.
2. Reiniciar el analizador: `Ctrl+Shift+P` → **"clangd: Restart language server"**.

> No borres ni modifiques el archivo `.clangd`; súbanlo al repositorio para que a todos les funcione igual.
