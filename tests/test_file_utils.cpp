// Tests de manejo de archivos (file_utils). No modifiques este archivo.
#include "file_utils.h"

#include <cstdio>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

static int fallos = 0;

#define CHECK(cond)                                                                 \
    do {                                                                            \
        if (!(cond)) {                                                              \
            std::cout << "  FALLA linea " << __LINE__ << ": " #cond "\n";           \
            ++fallos;                                                               \
        }                                                                           \
    } while (0)

#define CHECK_THROWS_RT(expr)                                                       \
    do {                                                                            \
        bool lanzo = false;                                                         \
        try { expr; } catch (const std::runtime_error&) { lanzo = true; }           \
        if (!lanzo) {                                                               \
            std::cout << "  FALLA linea " << __LINE__ << ": no lanzo runtime_error: " #expr "\n"; \
            ++fallos;                                                               \
        }                                                                           \
    } while (0)

static const std::string kTmp = "tmp_test_file_utils.txt";
static const std::string kNoExiste = "carpeta_que_no_existe_xyz/archivo.txt";

static void escribir(const std::string& ruta, const std::string& contenido) {
    std::ofstream out(ruta);
    out << contenido;
}

static void test_enteros_ida_y_vuelta() {
    const std::vector<int> datos{5, -3, 0, 42, 1000000};
    guardar_enteros(kTmp, datos);
    CHECK(cargar_enteros(kTmp) == datos);

    guardar_enteros(kTmp, {});
    CHECK(cargar_enteros(kTmp).empty());
    std::remove(kTmp.c_str());
}

static void test_contar_palabras() {
    escribir(kTmp, "Hola  mundo\nesto es\tuna prueba\n\n");
    CHECK(contar_palabras(kTmp) == 6);
    escribir(kTmp, "");
    CHECK(contar_palabras(kTmp) == 0);
    std::remove(kTmp.c_str());
}

static void test_alumnos_ida_y_vuelta() {
    const std::vector<Alumno> grupo{
        {"Ana Lopez", 95.5},
        {"Luis", 80.0},
        {"Maria Jose Perez", 100.0},
    };
    guardar_alumnos(kTmp, grupo);
    const std::vector<Alumno> leidos = cargar_alumnos(kTmp);
    CHECK(leidos.size() == 3);
    if (leidos.size() == 3) {
        CHECK(leidos[0].nombre == "Ana Lopez");      // nombres con espacios
        CHECK(leidos[0].promedio == 95.5);
        CHECK(leidos[2].nombre == "Maria Jose Perez");
        CHECK(leidos[2].promedio == 100.0);
    }
    std::remove(kTmp.c_str());
}

static void test_alumnos_formato_csv() {
    // Formato: una línea por alumno "nombre,promedio". Ignora líneas vacías.
    escribir(kTmp, "Pedro,88.5\n\nSofia,91\n");
    const std::vector<Alumno> leidos = cargar_alumnos(kTmp);
    CHECK(leidos.size() == 2);
    if (leidos.size() == 2) {
        CHECK(leidos[0].nombre == "Pedro");
        CHECK(leidos[0].promedio == 88.5);
        CHECK(leidos[1].promedio == 91.0);
    }

    escribir(kTmp, "Pedro,no_es_numero\n");
    CHECK_THROWS_RT(cargar_alumnos(kTmp));           // línea mal formada
    escribir(kTmp, "SinComa\n");
    CHECK_THROWS_RT(cargar_alumnos(kTmp));
    std::remove(kTmp.c_str());
}

static void test_promedio_grupo() {
    CHECK(promedio_grupo({}) == 0.0);
    CHECK(promedio_grupo({{"A", 80.0}, {"B", 90.0}}) == 85.0);
}

static void test_errores_de_archivo() {
    CHECK_THROWS_RT(cargar_enteros(kNoExiste));
    CHECK_THROWS_RT(contar_palabras(kNoExiste));
    CHECK_THROWS_RT(cargar_alumnos(kNoExiste));
    CHECK_THROWS_RT(guardar_enteros(kNoExiste, {1}));
    CHECK_THROWS_RT(guardar_alumnos(kNoExiste, {{"A", 1.0}}));
}

static void correr(const char* nombre, void (*test)()) {
    const int antes = fallos;
    try {
        test();
    } catch (const std::exception& e) {
        std::cout << "  EXCEPCION inesperada: " << e.what() << "\n";
        ++fallos;
    }
    std::cout << (fallos == antes ? "[OK]    " : "[FALLO] ") << nombre << "\n";
}

int main() {
    correr("enteros: guardar y cargar", test_enteros_ida_y_vuelta);
    correr("contar palabras", test_contar_palabras);
    correr("alumnos: guardar y cargar", test_alumnos_ida_y_vuelta);
    correr("alumnos: formato CSV y errores", test_alumnos_formato_csv);
    correr("promedio del grupo", test_promedio_grupo);
    correr("errores al abrir archivos", test_errores_de_archivo);

    if (fallos == 0) {
        std::cout << "FileUtils: todos los tests pasaron\n";
        return 0;
    }
    std::cout << "FileUtils: " << fallos << " comprobaciones fallaron\n";
    return 1;
}
