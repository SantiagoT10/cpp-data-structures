# Estructuras de datos en C++

Implementaciones en C++17 de estructuras de datos clásicas con memoria dinámica (`new`/`delete`), plantillas, recursividad y la regla de 3, cada una con su batería de pruebas automatizadas.

| Estructura | Archivo | Complejidad |
|---|---|---|
| LinkedList | `include/linked_list.h`, `src/linked_list.cpp` | Inserción en extremos, acceso al frente y tamaño: O(1); búsqueda, eliminación, inversión, copia y limpieza: O(n). |
| Stack<T> y parentesis_balanceados | `include/stack.h`, `include/balanced.h`, `src/balanced.cpp` | Operaciones de pila: O(1); copia y limpieza: O(n); comprobar paréntesis: O(n). |
| Queue<T> | `include/queue.h` | Inserción, extracción, acceso a extremos y tamaño: O(1); copia y limpieza: O(n). |
| BST | `include/bst.h`, `src/bst.cpp` | Insertar, buscar, eliminar y extremos: O(h), O(log n) promedio y O(n) peor caso; recorridos, altura, copia y limpieza: O(n). |
| file_utils | `include/file_utils.h`, `src/file_utils.cpp` | Lectura, escritura y conteo: O(n) según datos procesados; promedio del grupo: O(n). |

## Compilar

En Windows, con g++ de MinGW disponible en el PATH, desde PowerShell:

```powershell
.\build.ps1
```

Con CMake y un compilador de C++17 disponible:

```powershell
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

## Tests

- `tests/test_bst.cpp`
- `tests/test_file_utils.cpp`
- `tests/test_linked_list.cpp`
- `tests/test_queue.cpp`
- `tests/test_stack.cpp`
