#include "file_utils.h"

#include <fstream>
#include <iomanip>
#include <limits>
#include <stdexcept>

void guardar_enteros(const std::string& ruta, const std::vector<int>& datos) {
    std::ofstream out(ruta);
    if (!out) throw std::runtime_error("No se puede abrir: " + ruta);
    for (int valor : datos) out << valor << '\n';
}
std::vector<int> cargar_enteros(const std::string& ruta) {
    std::ifstream in(ruta);
    if (!in) throw std::runtime_error("No se puede abrir: " + ruta);
    std::vector<int> datos;
    int valor;
    while (in >> valor) datos.push_back(valor);
    return datos;
}
std::size_t contar_palabras(const std::string& ruta) {
    std::ifstream in(ruta);
    if (!in) throw std::runtime_error("No se puede abrir: " + ruta);
    std::size_t cantidad = 0;
    std::string palabra;
    while (in >> palabra) ++cantidad;
    return cantidad;
}
void guardar_alumnos(const std::string& ruta, const std::vector<Alumno>& alumnos) {
    std::ofstream out(ruta);
    if (!out) throw std::runtime_error("No se puede abrir: " + ruta);
    // Conserva suficiente precision para recuperar cada double.
    out << std::setprecision(std::numeric_limits<double>::max_digits10);
    for (const Alumno& alumno : alumnos) out << alumno.nombre << ',' << alumno.promedio << '\n';
}
std::vector<Alumno> cargar_alumnos(const std::string& ruta) {
    std::ifstream in(ruta);
    if (!in) throw std::runtime_error("No se puede abrir: " + ruta);
    std::vector<Alumno> alumnos;
    std::string linea;
    while (std::getline(in, linea)) {
        if (!linea.empty() && linea.back() == '\r') linea.pop_back();
        if (linea.empty()) continue;
        // La ultima coma permite conservar comas dentro del nombre.
        const std::size_t coma = linea.rfind(',');
        if (coma == std::string::npos) throw std::runtime_error("Alumno invalido en: " + ruta);
        const std::string numero = linea.substr(coma + 1);
        std::size_t fin = 0;
        double promedio;
        try {
            promedio = std::stod(numero, &fin);
        } catch (const std::exception&) {
            throw std::runtime_error("Promedio invalido en: " + ruta);
        }
        if (fin != numero.size()) throw std::runtime_error("Promedio invalido en: " + ruta);
        alumnos.push_back({linea.substr(0, coma), promedio});
    }
    return alumnos;
}
double promedio_grupo(const std::vector<Alumno>& alumnos) {
    if (alumnos.empty()) return 0.0;
    double suma = 0.0;
    for (const Alumno& alumno : alumnos) suma += alumno.promedio;
    return suma / alumnos.size();
}
