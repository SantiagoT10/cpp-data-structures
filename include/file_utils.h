#ifndef FILE_UTILS_H
#define FILE_UTILS_H

#include <cstddef>
#include <string>
#include <vector>

struct Alumno { std::string nombre; double promedio; };
void guardar_enteros(const std::string& ruta, const std::vector<int>& datos);
std::vector<int> cargar_enteros(const std::string& ruta);
std::size_t contar_palabras(const std::string& ruta);
void guardar_alumnos(const std::string& ruta, const std::vector<Alumno>& alumnos);
std::vector<Alumno> cargar_alumnos(const std::string& ruta);
double promedio_grupo(const std::vector<Alumno>& alumnos);
#endif
