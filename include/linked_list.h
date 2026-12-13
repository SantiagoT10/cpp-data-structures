#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <cstddef>
#include <string>

// Lista simplemente enlazada de enteros.
// Mantiene puntero a la cabeza (head_) y a la cola (tail_) para que
// push_back sea O(1). Toda la memoria se reserva con new y se libera con delete.
class LinkedList {
public:
    LinkedList();                                   // lista vacía
    ~LinkedList();                                  // libera todos los nodos

    // Regla de 3: copia profunda (cada lista tiene sus propios nodos).
    LinkedList(const LinkedList& other);
    LinkedList& operator=(const LinkedList& other); // debe soportar a = a

    void push_front(int value);                     // O(1)
    void push_back(int value);                      // O(1)

    // Lanzan std::out_of_range si la lista está vacía.
    int  front() const;                             // O(1)
    void pop_front();                               // O(1)

    bool contains(int value) const;                 // O(n)
    bool remove(int value);                         // O(n): borra la PRIMERA aparición; true si borró algo

    void reverse();                                 // O(n), sin reservar nodos nuevos
    void clear();                                   // O(n), deja la lista vacía y reutilizable

    std::size_t size() const;                       // O(1)
    bool empty() const;                             // O(1)

    // Formato exacto: "[]", "[7]", "[1, 2, 3]"
    std::string to_string() const;                  // O(n)

private:
    struct Node {
        int value;
        Node* next;
    };

    Node* head_;
    Node* tail_;
    std::size_t size_;
};

#endif
