// Tests de BST (árbol binario de búsqueda de enteros). No modifiques este archivo.
#include "bst.h"

#include <iostream>
#include <stdexcept>
#include <vector>

static int fallos = 0;

#define CHECK(cond)                                                                 \
    do {                                                                            \
        if (!(cond)) {                                                              \
            std::cout << "  FALLA linea " << __LINE__ << ": " #cond "\n";           \
            ++fallos;                                                               \
        }                                                                           \
    } while (0)

#define CHECK_THROWS(expr)                                                          \
    do {                                                                            \
        bool lanzo = false;                                                         \
        try { expr; } catch (const std::out_of_range&) { lanzo = true; }            \
        if (!lanzo) {                                                               \
            std::cout << "  FALLA linea " << __LINE__ << ": no lanzo out_of_range: " #expr "\n"; \
            ++fallos;                                                               \
        }                                                                           \
    } while (0)

using V = std::vector<int>;

//        50
//      /    \    .
//    30      70
//   /  \    /  \ .
//  20  40  60  80
static BST arbol_ejemplo() {
    BST t;
    for (int v : {50, 30, 70, 20, 40, 60, 80}) t.insert(v);
    return t;
}

static void test_vacio() {
    BST t;
    CHECK(t.empty());
    CHECK(t.size() == 0);
    CHECK(t.height() == 0);
    CHECK(!t.contains(1));
    CHECK(t.inorder() == V{});
    CHECK(t.level_order() == V{});
    CHECK_THROWS(t.min());
    CHECK_THROWS(t.max());
    CHECK(!t.remove(1));
}

static void test_insert_y_contains() {
    BST t = arbol_ejemplo();
    CHECK(t.size() == 7);
    CHECK(t.contains(40));
    CHECK(t.contains(80));
    CHECK(!t.contains(45));
    CHECK(!t.insert(40));       // sin duplicados
    CHECK(t.size() == 7);
    CHECK(t.insert(45));
    CHECK(t.size() == 8);
}

static void test_recorridos() {
    BST t = arbol_ejemplo();
    CHECK(t.inorder() == (V{20, 30, 40, 50, 60, 70, 80}));      // siempre ordenado
    CHECK(t.preorder() == (V{50, 30, 20, 40, 70, 60, 80}));
    CHECK(t.postorder() == (V{20, 40, 30, 60, 80, 70, 50}));
    CHECK(t.level_order() == (V{50, 30, 70, 20, 40, 60, 80}));  // por niveles (BFS)
}

static void test_min_max_height() {
    BST t = arbol_ejemplo();
    CHECK(t.min() == 20);
    CHECK(t.max() == 80);
    CHECK(t.height() == 3);     // vacío = 0, una hoja = 1

    BST degenerado;             // insertar ordenado lo vuelve una "lista"
    for (int v = 1; v <= 5; ++v) degenerado.insert(v);
    CHECK(degenerado.height() == 5);
}

static void test_remove_hoja() {
    BST t = arbol_ejemplo();
    CHECK(t.remove(20));
    CHECK(!t.contains(20));
    CHECK(t.inorder() == (V{30, 40, 50, 60, 70, 80}));
    CHECK(t.size() == 6);
}

static void test_remove_un_hijo() {
    BST t = arbol_ejemplo();
    t.remove(20);               // 30 queda con un solo hijo (40)
    CHECK(t.remove(30));
    CHECK(t.inorder() == (V{40, 50, 60, 70, 80}));
    CHECK(t.preorder() == (V{50, 40, 70, 60, 80}));
}

static void test_remove_dos_hijos() {
    BST t = arbol_ejemplo();
    CHECK(t.remove(70));        // dos hijos: lo reemplaza su sucesor inorder (80, el mínimo del subárbol derecho)
    CHECK(t.inorder() == (V{20, 30, 40, 50, 60, 80}));
    CHECK(t.preorder() == (V{50, 30, 20, 40, 80, 60}));

    CHECK(t.remove(50));        // la raíz con dos hijos
    CHECK(t.inorder() == (V{20, 30, 40, 60, 80}));
    CHECK(t.preorder().front() == 60);
    CHECK(!t.remove(999));
    CHECK(t.size() == 5);
}

static void test_vaciar_con_remove() {
    BST t = arbol_ejemplo();
    for (int v : {50, 30, 70, 20, 40, 60, 80}) CHECK(t.remove(v));
    CHECK(t.empty());
    CHECK(t.height() == 0);
    t.insert(1);
    CHECK(t.inorder() == V{1});
}

static void test_copia() {
    BST a = arbol_ejemplo();
    BST b(a);
    CHECK(b.preorder() == a.preorder());    // misma forma, no solo mismos valores
    b.remove(50);
    b.insert(99);
    CHECK(a.contains(50));
    CHECK(!a.contains(99));
    CHECK(a.size() == 7);

    BST c;
    c.insert(1);
    c = a;
    CHECK(c.preorder() == a.preorder());
    CHECK(!c.contains(1));

    BST& ref = a;
    a = ref;                    // autoasignación
    CHECK(a.size() == 7);
    CHECK(a.inorder() == (V{20, 30, 40, 50, 60, 70, 80}));
}

static void test_clear_y_muchos() {
    BST t;
    // Inserta en orden "mezclado" para que no quede degenerado.
    for (int i = 0; i < 1000; ++i) t.insert((i * 7919) % 1000);
    CHECK(t.size() == 1000);
    V esperado;
    for (int i = 0; i < 1000; ++i) esperado.push_back(i);
    CHECK(t.inorder() == esperado);
    t.clear();
    CHECK(t.empty());
    t.insert(3);
    CHECK(t.contains(3));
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
    correr("vacio", test_vacio);
    correr("insert y contains", test_insert_y_contains);
    correr("recorridos", test_recorridos);
    correr("min, max y altura", test_min_max_height);
    correr("remove hoja", test_remove_hoja);
    correr("remove con un hijo", test_remove_un_hijo);
    correr("remove con dos hijos", test_remove_dos_hijos);
    correr("vaciar con remove", test_vaciar_con_remove);
    correr("copia (regla de 3)", test_copia);
    correr("clear y 1000 elementos", test_clear_y_muchos);

    if (fallos == 0) {
        std::cout << "BST: todos los tests pasaron\n";
        return 0;
    }
    std::cout << "BST: " << fallos << " comprobaciones fallaron\n";
    return 1;
}
