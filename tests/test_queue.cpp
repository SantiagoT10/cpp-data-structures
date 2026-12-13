// Tests de Queue<T>. No modifiques este archivo.
#include "queue.h"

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
    Queue<int> q;
    CHECK(q.empty());
    CHECK(q.size() == 0);
    CHECK_THROWS(q.front());
    CHECK_THROWS(q.back());
    CHECK_THROWS(q.pop());
}

static void test_fifo() {
    Queue<int> q;
    q.push(1);
    q.push(2);
    q.push(3);
    CHECK(q.size() == 3);
    CHECK(q.front() == 1);      // el primero en entrar
    CHECK(q.back() == 3);
    q.pop();
    CHECK(q.front() == 2);
    q.pop();
    CHECK(q.front() == 3);
    CHECK(q.back() == 3);       // un solo elemento: frente y final son el mismo
    q.pop();
    CHECK(q.empty());
    q.push(7);                  // si back_ quedó colgando, esto falla
    CHECK(q.front() == 7);
    CHECK(q.back() == 7);
}

static void test_intercalado() {
    Queue<int> q;
    q.push(1);
    q.push(2);
    q.pop();
    q.push(3);
    q.push(4);
    q.pop();
    CHECK(q.front() == 3);
    CHECK(q.back() == 4);
    CHECK(q.size() == 2);
}

static void test_referencias_y_tipos() {
    Queue<std::string> q;
    q.push("a");
    q.push("b");
    q.front() = "x";
    q.back() = "y";
    const Queue<std::string>& ref = q;
    CHECK(ref.front() == "x");
    CHECK(ref.back() == "y");
}

static void test_copia() {
    Queue<int> a;
    for (int v : {1, 2, 3}) a.push(v);

    Queue<int> b(a);
    CHECK(b.front() == 1);
    CHECK(b.back() == 3);
    b.pop();
    b.push(4);
    CHECK(a.front() == 1);      // el original no cambia
    CHECK(a.size() == 3);
    CHECK(b.front() == 2);
    CHECK(b.back() == 4);

    Queue<int> c;
    c.push(100);
    c = a;
    CHECK(c.front() == 1);
    CHECK(c.back() == 3);
    CHECK(c.size() == 3);

    Queue<int>& ref = a;
    a = ref;                    // autoasignación
    CHECK(a.front() == 1);
    CHECK(a.size() == 3);
}

static void test_clear_y_muchos() {
    Queue<int> q;
    for (int i = 0; i < 10000; ++i) q.push(i);
    CHECK(q.front() == 0);
    CHECK(q.back() == 9999);
    q.clear();
    CHECK(q.empty());
    q.push(5);
    CHECK(q.front() == 5);
    CHECK(q.back() == 5);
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
    correr("vacia", test_vacia);
    correr("FIFO", test_fifo);
    correr("push/pop intercalados", test_intercalado);
    correr("referencias y otros tipos", test_referencias_y_tipos);
    correr("copia (regla de 3)", test_copia);
    correr("clear y 10000 elementos", test_clear_y_muchos);

    if (fallos == 0) {
        std::cout << "Queue: todos los tests pasaron\n";
        return 0;
    }
    std::cout << "Queue: " << fallos << " comprobaciones fallaron\n";
    return 1;
}
