/**
 * ============================================================================
 * benchmark.cpp - Contraste empirico: ListaDobleCircular vs. Arreglo dinamico
 * ============================================================================
 * Compilacion:
 *   g++ -std=c++17 -O2 -Wall -Wextra -Wno-unused-parameter benchmark.cpp \
 *       cancion.cpp lista_simple.cpp lista_doble_circular.cpp reproduccion.cpp \
 *       -o benchmark
 * ============================================================================
 */

#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>
#include <utility>

#include "cancion.h"
#include "lista_doble_circular.h"
#include "lista_simple.h"

namespace {

// Arreglo dinamico manual (sin contenedores STL) para comparacion justa
class ArregloCanciones {
private:
    Cancion* datos;
    int tamano;
    int capacidad;
    int actual;

public:
    explicit ArregloCanciones(int cap)
        : datos(new Cancion[cap]), tamano(0), capacidad(cap), actual(0) {}

    ~ArregloCanciones() {
        delete[] datos;
    }

    int getTamano() const { return tamano; }
    int getCapacidad() const { return capacidad; }

    void insertarAlFinal(const Cancion& c) {
        if (tamano >= capacidad) return;
        datos[tamano] = c;
        ++tamano;
    }

    void insertarAlInicio(const Cancion& c) {
        if (tamano >= capacidad) return;
        for (int i = tamano; i > 0; --i) {
            datos[i] = std::move(datos[i - 1]);
        }
        datos[0] = c;
        ++tamano;
    }

    bool eliminarAlInicio() {
        if (tamano == 0) return false;
        for (int i = 0; i < tamano - 1; ++i) {
            datos[i] = std::move(datos[i + 1]);
        }
        --tamano;
        return true;
    }

    bool eliminarEnPosicion(int pos) {
        if (pos < 0 || pos >= tamano) return false;
        for (int i = pos; i < tamano - 1; ++i) {
            datos[i] = std::move(datos[i + 1]);
        }
        --tamano;
        return true;
    }

    const Cancion* siguienteCancion() {
        if (tamano == 0) return nullptr;
        actual = (actual + 1) % tamano;
        return &datos[actual];
    }

    const Cancion* anteriorCancion() {
        if (tamano == 0) return nullptr;
        actual = (actual - 1 + tamano) % tamano;
        return &datos[actual];
    }

    bool buscarPorId(int id, Cancion& salida) const {
        for (int i = 0; i < tamano; ++i) {
            if (datos[i].getId() == id) {
                salida = datos[i];
                return true;
            }
        }
        return false;
    }
};

Cancion crearCancionSintetica(int id, std::mt19937& rng) {
    static const char* GENEROS[] = {"Rock", "Pop", "Jazz", "Electronica", "Indie"};
    std::uniform_int_distribution<int> distDur(120, 420);
    std::uniform_int_distribution<int> distGen(0, 4);
    return Cancion(
        id,
        "Pista_" + std::to_string(id),
        "Artista_" + std::to_string((id % 250) + 1),
        distDur(rng),
        GENEROS[distGen(rng)]
    );
}

struct ResultadoFila {
    int n;
    std::string operacion;
    int opsPorCorrida;
    double tiempoListaMs;
    double tiempoArregloMs;
};

using Reloj = std::chrono::steady_clock;

double medirMs(const Reloj::time_point& inicio, const Reloj::time_point& fin) {
    return std::chrono::duration<double, std::milli>(fin - inicio).count();
}

} // namespace

int main() {
    const int TAMANOS[] = {1000, 10000, 50000};
    const int NUM_TAMANOS = 3;
    const int REPETICIONES = 5;
    const int OPS_EDICION = 500;
    const int OPS_NAVEGACION = 100000;
    const int OPS_BUSQUEDA = 200;
    const unsigned int SEMILLA = 2026;

    std::ofstream csv("resultados_benchmark.csv");
    csv << "n;operacion;ops_por_corrida;lista_ms;arreglo_ms;lista_us_por_op;arreglo_us_por_op\n";

    std::cout << "==========================================================================\n";
    std::cout << "  BENCHMARK EXPERIMENTAL - ListaDobleCircular / ListaSimple vs. Arreglo\n";
    std::cout << "  Semilla fija: " << SEMILLA << " | Repeticiones promediadas: " << REPETICIONES << "\n";
    std::cout << "==========================================================================\n\n";

    std::cout << std::left
              << std::setw(8)  << "n"
              << std::setw(24) << "Operacion"
              << std::setw(10) << "Ops"
              << std::setw(16) << "Lista (ms)"
              << std::setw(16) << "Arreglo (ms)" << "\n";
    std::cout << "--------------------------------------------------------------------------\n";

    volatile long long sumidero = 0; // Evita que -O2 elimine el ciclo de navegacion/busqueda

    for (int t = 0; t < NUM_TAMANOS; ++t) {
        int n = TAMANOS[t];

        // Generar catalogo base reproducible para este n
        std::mt19937 rngBase(SEMILLA + static_cast<unsigned int>(n));
        Cancion* base = new Cancion[n + OPS_EDICION];
        for (int i = 0; i < n + OPS_EDICION; ++i) {
            base[i] = crearCancionSintetica(i + 1, rngBase);
        }

        auto registrar = [&](const std::string& nombreOp, int ops, double msLista, double msArreglo) {
            double usLista = (msLista * 1000.0) / ops;
            double usArreglo = (msArreglo * 1000.0) / ops;
            std::cout << std::left
                      << std::setw(8)  << n
                      << std::setw(24) << nombreOp
                      << std::setw(10) << ops
                      << std::fixed << std::setprecision(4)
                      << std::setw(16) << msLista
                      << std::setw(16) << msArreglo << "\n";

            csv << n << ";" << nombreOp << ";" << ops << ";"
                << std::fixed << std::setprecision(6)
                << msLista << ";" << msArreglo << ";"
                << usLista << ";" << usArreglo << "\n";
        };

        // 1. Insercion al inicio (OPS_EDICION inserciones sobre estructura de tamano n)
        {
            double sumaLista = 0.0, sumaArr = 0.0;
            for (int r = 0; r < REPETICIONES; ++r) {
                ListaDobleCircular lista("Bench");
                ArregloCanciones arr(n + OPS_EDICION);
                for (int i = 0; i < n; ++i) {
                    lista.insertarAlFinal(base[i]);
                    arr.insertarAlFinal(base[i]);
                }

                auto t0 = Reloj::now();
                for (int k = 0; k < OPS_EDICION; ++k) {
                    lista.insertarAlInicio(base[n + k]);
                }
                auto t1 = Reloj::now();
                sumaLista += medirMs(t0, t1);

                auto t2 = Reloj::now();
                for (int k = 0; k < OPS_EDICION; ++k) {
                    arr.insertarAlInicio(base[n + k]);
                }
                auto t3 = Reloj::now();
                sumaArr += medirMs(t2, t3);
            }
            registrar("Insertar al inicio", OPS_EDICION, sumaLista / REPETICIONES, sumaArr / REPETICIONES);
        }

        // 2. Insercion al final (OPS_EDICION inserciones sobre estructura de tamano n)
        {
            double sumaLista = 0.0, sumaArr = 0.0;
            for (int r = 0; r < REPETICIONES; ++r) {
                ListaDobleCircular lista("Bench");
                ArregloCanciones arr(n + OPS_EDICION);
                for (int i = 0; i < n; ++i) {
                    lista.insertarAlFinal(base[i]);
                    arr.insertarAlFinal(base[i]);
                }

                auto t0 = Reloj::now();
                for (int k = 0; k < OPS_EDICION; ++k) {
                    lista.insertarAlFinal(base[n + k]);
                }
                auto t1 = Reloj::now();
                sumaLista += medirMs(t0, t1);

                auto t2 = Reloj::now();
                for (int k = 0; k < OPS_EDICION; ++k) {
                    arr.insertarAlFinal(base[n + k]);
                }
                auto t3 = Reloj::now();
                sumaArr += medirMs(t2, t3);
            }
            registrar("Insertar al final", OPS_EDICION, sumaLista / REPETICIONES, sumaArr / REPETICIONES);
        }

        // 3. Eliminacion al inicio (OPS_EDICION eliminaciones desde tamano n)
        {
            double sumaLista = 0.0, sumaArr = 0.0;
            for (int r = 0; r < REPETICIONES; ++r) {
                ListaDobleCircular lista("Bench");
                ArregloCanciones arr(n);
                for (int i = 0; i < n; ++i) {
                    lista.insertarAlFinal(base[i]);
                    arr.insertarAlFinal(base[i]);
                }

                auto t0 = Reloj::now();
                for (int k = 0; k < OPS_EDICION; ++k) {
                    lista.eliminarAlInicio();
                }
                auto t1 = Reloj::now();
                sumaLista += medirMs(t0, t1);

                auto t2 = Reloj::now();
                for (int k = 0; k < OPS_EDICION; ++k) {
                    arr.eliminarAlInicio();
                }
                auto t3 = Reloj::now();
                sumaArr += medirMs(t2, t3);
            }
            registrar("Eliminar al inicio", OPS_EDICION, sumaLista / REPETICIONES, sumaArr / REPETICIONES);
        }

        // 4. Eliminacion en posicion intermedia (tamano / 2)
        {
            double sumaLista = 0.0, sumaArr = 0.0;
            for (int r = 0; r < REPETICIONES; ++r) {
                ListaDobleCircular lista("Bench");
                ArregloCanciones arr(n);
                for (int i = 0; i < n; ++i) {
                    lista.insertarAlFinal(base[i]);
                    arr.insertarAlFinal(base[i]);
                }

                auto t0 = Reloj::now();
                for (int k = 0; k < OPS_EDICION; ++k) {
                    lista.eliminarEnPosicion(lista.getTamano() / 2);
                }
                auto t1 = Reloj::now();
                sumaLista += medirMs(t0, t1);

                auto t2 = Reloj::now();
                for (int k = 0; k < OPS_EDICION; ++k) {
                    arr.eliminarEnPosicion(arr.getTamano() / 2);
                }
                auto t3 = Reloj::now();
                sumaArr += medirMs(t2, t3);
            }
            registrar("Eliminar en medio", OPS_EDICION, sumaLista / REPETICIONES, sumaArr / REPETICIONES);
        }

        // 5. Navegacion circular (siguiente y anterior)
        {
            double sumaLista = 0.0, sumaArr = 0.0;
            ListaDobleCircular lista("Bench");
            ArregloCanciones arr(n);
            for (int i = 0; i < n; ++i) {
                lista.insertarAlFinal(base[i]);
                arr.insertarAlFinal(base[i]);
            }

            for (int r = 0; r < REPETICIONES; ++r) {
                long long acc = 0;
                auto t0 = Reloj::now();
                for (int k = 0; k < OPS_NAVEGACION; ++k) {
                    const Cancion* c = (k % 2 == 0) ? lista.siguienteCancion() : lista.anteriorCancion();
                    acc += c->getId();
                }
                auto t1 = Reloj::now();
                sumaLista += medirMs(t0, t1);
                sumidero += acc;

                acc = 0;
                auto t2 = Reloj::now();
                for (int k = 0; k < OPS_NAVEGACION; ++k) {
                    const Cancion* c = (k % 2 == 0) ? arr.siguienteCancion() : arr.anteriorCancion();
                    acc += c->getId();
                }
                auto t3 = Reloj::now();
                sumaArr += medirMs(t2, t3);
                sumidero += acc;
            }
            registrar("Navegacion circular", OPS_NAVEGACION, sumaLista / REPETICIONES, sumaArr / REPETICIONES);
        }

        // 6. Busqueda secuencial por ID (ListaSimple vs Arreglo)
        {
            double sumaLista = 0.0, sumaArr = 0.0;
            ListaSimple bib;
            ArregloCanciones arr(n);
            for (int i = 0; i < n; ++i) {
                bib.agregarAlFinal(base[i]);
                arr.insertarAlFinal(base[i]);
            }

            std::mt19937 rngBusq(SEMILLA + 99);
            std::uniform_int_distribution<int> distId(1, n);
            int idsConsulta[OPS_BUSQUEDA];
            for (int k = 0; k < OPS_BUSQUEDA; ++k) {
                idsConsulta[k] = distId(rngBusq);
            }

            for (int r = 0; r < REPETICIONES; ++r) {
                Cancion encontrada;
                long long acc = 0;
                auto t0 = Reloj::now();
                for (int k = 0; k < OPS_BUSQUEDA; ++k) {
                    if (bib.buscarPorId(idsConsulta[k], encontrada)) {
                        acc += encontrada.getId();
                    }
                }
                auto t1 = Reloj::now();
                sumaLista += medirMs(t0, t1);
                sumidero += acc;

                acc = 0;
                auto t2 = Reloj::now();
                for (int k = 0; k < OPS_BUSQUEDA; ++k) {
                    if (arr.buscarPorId(idsConsulta[k], encontrada)) {
                        acc += encontrada.getId();
                    }
                }
                auto t3 = Reloj::now();
                sumaArr += medirMs(t2, t3);
                sumidero += acc;
            }
            registrar("Busqueda por ID", OPS_BUSQUEDA, sumaLista / REPETICIONES, sumaArr / REPETICIONES);
        }

        delete[] base;
        std::cout << "--------------------------------------------------------------------------\n";
    }

    // Reporte de consumo de memoria estructural (bytes por objeto y total por n)
    std::cout << "\n=== CONSUMO DE MEMORIA ESTRUCTURAL (sin contar buffers dinamicos internos de std::string) ===\n";
    std::cout << "sizeof(Cancion)            = " << sizeof(Cancion) << " bytes\n";
    std::cout << "sizeof(NodoSimple)         = " << sizeof(NodoSimple) << " bytes\n";
    std::cout << "sizeof(NodoDoble)          = " << sizeof(NodoDoble) << " bytes\n";
    std::cout << "sizeof(ListaDobleCircular) = " << sizeof(ListaDobleCircular) << " bytes\n\n";

    std::cout << std::left
              << std::setw(10) << "n"
              << std::setw(22) << "ListaDoble (KB)"
              << std::setw(22) << "Arreglo exacto (KB)"
              << std::setw(22) << "Sobrecosto (%)" << "\n";
    std::cout << "--------------------------------------------------------------------------\n";

    csv << "\n# TAMANO_ESTRUCTURAS\n";
    csv << "estructura;bytes;diferencia_vs_cancion_bytes;sobrecosto_porc\n";
    csv << "Cancion;" << sizeof(Cancion) << ";0;0.00\n";
    csv << "NodoSimple;" << sizeof(NodoSimple) << ";"
        << (sizeof(NodoSimple) - sizeof(Cancion)) << ";"
        << std::fixed << std::setprecision(2)
        << (static_cast<double>(sizeof(NodoSimple) - sizeof(Cancion)) / sizeof(Cancion) * 100.0) << "\n";
    csv << "NodoDoble;" << sizeof(NodoDoble) << ";"
        << (sizeof(NodoDoble) - sizeof(Cancion)) << ";"
        << std::fixed << std::setprecision(2)
        << (static_cast<double>(sizeof(NodoDoble) - sizeof(Cancion)) / sizeof(Cancion) * 100.0) << "\n";
    csv << "ListaSimple;" << sizeof(ListaSimple) << ";0;0.00\n";
    csv << "ListaDobleCircular;" << sizeof(ListaDobleCircular) << ";0;0.00\n";
    csv << "ArregloCanciones;" << sizeof(ArregloCanciones) << ";0;0.00\n";
    csv << "\n# MEMORIA_ESTRUCTURAL\n";
    csv << "n;lista_doble_bytes;arreglo_exacto_bytes;lista_doble_kb;arreglo_exacto_kb;sobrecosto_porc\n";

    for (int t = 0; t < NUM_TAMANOS; ++t) {
        int n = TAMANOS[t];
        std::size_t bytesLista = sizeof(ListaDobleCircular) + static_cast<std::size_t>(n) * sizeof(NodoDoble);
        std::size_t bytesArreglo = sizeof(ArregloCanciones) + static_cast<std::size_t>(n) * sizeof(Cancion);
        double kbLista = static_cast<double>(bytesLista) / 1024.0;
        double kbArr = static_cast<double>(bytesArreglo) / 1024.0;
        double sobrecosto = ((static_cast<double>(bytesLista) - static_cast<double>(bytesArreglo))
                            / static_cast<double>(bytesArreglo)) * 100.0;

        std::cout << std::left
                  << std::setw(10) << n
                  << std::fixed << std::setprecision(2)
                  << std::setw(22) << kbLista
                  << std::setw(22) << kbArr
                  << std::setw(22) << sobrecosto << "\n";

        csv << n << ";" << bytesLista << ";" << bytesArreglo << ";"
            << std::fixed << std::setprecision(2)
            << kbLista << ";" << kbArr << ";" << sobrecosto << "\n";
    }

    csv.close();
    std::cout << "\n[OK] Resultados exportados a 'resultados_benchmark.csv' (sumidero=" << sumidero << ").\n";
    return 0;
}