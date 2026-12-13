// Tests de LinkedList. No modifiques este archivo: tu implementación debe pasarlos todos.
#include "linked_list.h"

#include <iostream>
#include <stdexcept>
#include <string>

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

static void test_vacia() {
    LinkedList l;
    CHECK(l.empty());
    CHECK(l.size() == 0);
    CHECK(l.to_string() == "[]");
    CHECK(!l.contains(1));
    CHECK_THROWS(l.front());
    CHECK_THROWS(l.pop_front());
}

static void test_push() {
    LinkedList l;
    l.push_back(2);
    l.push_back(3);
    l.push_front(1);
    CHECK(l.to_string() == "[1, 2, 3]");
    CHECK(l.size() == 3);
    CHECK(l.front() == 1);
    CHECK(!l.empty());

    LinkedList solo_front;
    solo_front.push_front(5);   // la cola también debe apuntar a este nodo
    solo_front.push_back(6);
    CHECK(solo_front.to_string() == "[5, 6]");
}

static void test_pop_hasta_vaciar() {
    LinkedList l;
    l.push_back(1);
    l.push_back(2);
    l.pop_front();
    CHECK(l.front() == 2);
    l.pop_front();
    CHECK(l.empty());
    CHECK(l.to_string() == "[]");
    l.push_back(9);             // si tail_ quedó colgando, esto falla o truena
    CHECK(l.to_string() == "[9]");
    CHECK(l.front() == 9);
}

static void test_contains_remove() {
    LinkedList l;
    for (int v : {1, 2, 3, 2, 4}) l.push_back(v);
    CHECK(l.contains(3));
    CHECK(!l.contains(7));

    CHECK(l.remove(1));         // cabeza
    CHECK(l.to_string() == "[2, 3, 2, 4]");
    CHECK(l.remove(2));         // solo la primera aparición
    CHECK(l.to_string() == "[3, 2, 4]");
    CHECK(l.remove(4));         // cola
    CHECK(l.to_string() == "[3, 2]");
    CHECK(!l.remove(99));       // no existe
    CHECK(l.size() == 2);

    l.push_back(5);             // la cola debe haberse actualizado al borrar el 4
    CHECK(l.to_string() == "[3, 2, 5]");

    LinkedList uno;
    uno.push_back(8);
    CHECK(uno.remove(8));
    CHECK(uno.empty());
    uno.push_back(1);
    CHECK(uno.to_string() == "[1]");
}

static void test_reverse() {
    LinkedList vacia;
    vacia.reverse();
    CHECK(vacia.to_string() == "[]");

    LinkedList uno;
    uno.push_back(1);
    uno.reverse();
    CHECK(uno.to_string() == "[1]");

    LinkedList l;
    for (int v : {1, 2, 3, 4}) l.push_back(v);
    l.reverse();
    CHECK(l.to_string() == "[4, 3, 2, 1]");
    CHECK(l.front() == 4);
    l.push_back(0);             // la cola ahora es el antiguo primer nodo
    CHECK(l.to_string() == "[4, 3, 2, 1, 0]");
    CHECK(l.size() == 5);
}

static void test_copia() {
    LinkedList a;
    for (int v : {1, 2, 3}) a.push_back(v);

    LinkedList b(a);            // constructor de copia
    b.push_back(4);
    b.pop_front();
    CHECK(a.to_string() == "[1, 2, 3]");   // el original no cambia
    CHECK(b.to_string() == "[2, 3, 4]");

    LinkedList c;
    c.push_back(100);
    c = a;                      // asignación: debe liberar el 100 y copiar
    CHECK(c.to_string() == "[1, 2, 3]");
    c.push_back(5);
    CHECK(a.size() == 3);

    LinkedList& ref = a;
    a = ref;                    // autoasignación
    CHECK(a.to_string() == "[1, 2, 3]");

    LinkedList vacia;
    LinkedList d(vacia);
    CHECK(d.empty());
    d.push_back(1);
    CHECK(d.to_string() == "[1]");
}

static void test_clear_y_muchos() {
    LinkedList l;
    for (int i = 0; i < 10000; ++i) l.push_back(i);
    CHECK(l.size() == 10000);
    l.clear();
    CHECK(l.empty());
    CHECK(l.to_string() == "[]");
    l.push_back(7);
    CHECK(l.to_string() == "[7]");
}

// Corre un test y atrapa excepciones inesperadas para que los demás sigan corriendo.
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
    correr("vacia", test_vacia);
    correr("push", test_push);
    correr("pop hasta vaciar", test_pop_hasta_vaciar);
    correr("contains / remove", test_contains_remove);
    correr("reverse", test_reverse);
    correr("copia (regla de 3)", test_copia);
    correr("clear y 10000 elementos", test_clear_y_muchos);

    if (fallos == 0) {
        std::cout << "LinkedList: todos los tests pasaron\n";
        return 0;
    }
    std::cout << "LinkedList: " << fallos << " comprobaciones fallaron\n";
    return 1;
}
