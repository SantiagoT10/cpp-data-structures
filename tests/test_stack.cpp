// Tests de Stack<T> y de parentesis_balanceados. No modifiques este archivo.
#include "stack.h"
#include "balanced.h"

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
    Stack<int> s;
    CHECK(s.empty());
    CHECK(s.size() == 0);
    CHECK_THROWS(s.top());
    CHECK_THROWS(s.pop());
}

static void test_lifo() {
    Stack<int> s;
    s.push(1);
    s.push(2);
    s.push(3);
    CHECK(s.size() == 3);
    CHECK(s.top() == 3);        // el último en entrar
    s.pop();
    CHECK(s.top() == 2);
    s.pop();
    s.pop();
    CHECK(s.empty());
    s.push(9);                  // reutilizable después de vaciarse
    CHECK(s.top() == 9);
    CHECK(s.size() == 1);
}

static void test_top_modificable() {
    Stack<int> s;
    s.push(5);
    s.top() = 50;               // top() no const devuelve referencia
    CHECK(s.top() == 50);

    const Stack<int>& ref = s;
    CHECK(ref.top() == 50);     // top() const
}

static void test_otros_tipos() {
    Stack<std::string> palabras;
    palabras.push("hola");
    palabras.push("mundo");
    CHECK(palabras.top() == "mundo");
    palabras.pop();
    CHECK(palabras.top() == "hola");

    Stack<char> c;
    c.push('(');
    CHECK(c.top() == '(');
}

static void test_copia() {
    Stack<int> a;
    for (int v : {1, 2, 3}) a.push(v);

    Stack<int> b(a);            // copia profunda: mismo orden
    CHECK(b.size() == 3);
    CHECK(b.top() == 3);
    b.pop();
    b.push(30);
    CHECK(a.top() == 3);        // el original no cambia
    CHECK(a.size() == 3);

    // b debe tener 1, 2, 30 de abajo hacia arriba
    CHECK(b.top() == 30); b.pop();
    CHECK(b.top() == 2);  b.pop();
    CHECK(b.top() == 1);  b.pop();
    CHECK(b.empty());

    Stack<int> c;
    c.push(100);
    c = a;                      // asignación
    CHECK(c.size() == 3);
    CHECK(c.top() == 3);
    c.pop();
    CHECK(a.top() == 3);

    Stack<int>& ref = a;
    a = ref;                    // autoasignación
    CHECK(a.size() == 3);
    CHECK(a.top() == 3);
}

static void test_clear_y_muchos() {
    Stack<int> s;
    for (int i = 0; i < 10000; ++i) s.push(i);
    CHECK(s.size() == 10000);
    CHECK(s.top() == 9999);
    s.clear();
    CHECK(s.empty());
    s.push(1);
    CHECK(s.top() == 1);
}

static void test_parentesis() {
    CHECK(parentesis_balanceados(""));
    CHECK(parentesis_balanceados("()"));
    CHECK(parentesis_balanceados("()[]{}"));
    CHECK(parentesis_balanceados("{[()]}"));
    CHECK(parentesis_balanceados("int main() { return v[0]; }"));   // ignora otros caracteres

    CHECK(!parentesis_balanceados("("));
    CHECK(!parentesis_balanceados(")"));             // cierra sin abrir: pila vacía
    CHECK(!parentesis_balanceados("(]"));            // tipo distinto
    CHECK(!parentesis_balanceados("([)]"));          // orden cruzado
    CHECK(!parentesis_balanceados("{[}"));
    CHECK(!parentesis_balanceados("(()"));           // sobra uno abierto al final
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
    correr("LIFO", test_lifo);
    correr("top modificable y const", test_top_modificable);
    correr("otros tipos (string, char)", test_otros_tipos);
    correr("copia (regla de 3)", test_copia);
    correr("clear y 10000 elementos", test_clear_y_muchos);
    correr("parentesis balanceados", test_parentesis);

    if (fallos == 0) {
        std::cout << "Stack: todos los tests pasaron\n";
        return 0;
    }
    std::cout << "Stack: " << fallos << " comprobaciones fallaron\n";
    return 1;
}
