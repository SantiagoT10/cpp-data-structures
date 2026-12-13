#include "linked_list.h"

#include <sstream>
#include <stdexcept>
#include <utility>

LinkedList::LinkedList() : head_(nullptr), tail_(nullptr), size_(0) {}

LinkedList::~LinkedList() {
    clear();
}

LinkedList::LinkedList(const LinkedList& other) : head_(nullptr), tail_(nullptr), size_(0) {
    // Si falla una reserva, libera los nodos ya copiados.
    try {
        for (Node* current = other.head_; current != nullptr; current = current->next) {
            push_back(current->value);
        }
    } catch (...) {
        clear();
        throw;
    }
}

LinkedList& LinkedList::operator=(const LinkedList& other) {
    // La autoasignacion no necesita cambios.
    if (this != &other) {
        // Copia primero para conservar la lista original si falla una reserva.
        LinkedList copy(other);
        std::swap(head_, copy.head_);
        std::swap(tail_, copy.tail_);
        std::swap(size_, copy.size_);
    }
    return *this;
}

void LinkedList::push_front(int value) {
    Node* node = new Node{value, head_};
    head_ = node;
    // El primer nodo tambien es la cola.
    if (tail_ == nullptr) {
        tail_ = node;
    }
    ++size_;
}

void LinkedList::push_back(int value) {
    Node* node = new Node{value, nullptr};
    // En una lista vacia, el nuevo nodo tambien es la cabeza.
    if (tail_ == nullptr) {
        head_ = node;
    } else {
        tail_->next = node;
    }
    tail_ = node;
    ++size_;
}

int LinkedList::front() const {
    if (head_ == nullptr) {
        throw std::out_of_range("front() en lista vacia");
    }
    return head_->value;
}

void LinkedList::pop_front() {
    if (head_ == nullptr) {
        throw std::out_of_range("pop_front() en lista vacia");
    }
    Node* removed = head_;
    head_ = head_->next;
    delete removed;
    --size_;
    // Al quitar el ultimo nodo, la cola ya no apunta a ningun nodo.
    if (head_ == nullptr) {
        tail_ = nullptr;
    }
}

bool LinkedList::contains(int value) const {
    for (Node* current = head_; current != nullptr; current = current->next) {
        if (current->value == value) {
            return true;
        }
    }
    return false;
}

bool LinkedList::remove(int value) {
    Node* previous = nullptr;
    Node* current = head_;
    while (current != nullptr && current->value != value) {
        previous = current;
        current = current->next;
    }
    if (current == nullptr) {
        return false;
    }
    // La cabeza se actualiza de forma distinta al resto de los nodos.
    if (previous == nullptr) {
        head_ = current->next;
    } else {
        previous->next = current->next;
    }
    // Si se borra la cola, el anterior pasa a ser la nueva cola.
    if (current == tail_) {
        tail_ = previous;
    }
    delete current;
    --size_;
    return true;
}

void LinkedList::reverse() {
    Node* previous = nullptr;
    Node* current = head_;
    // La cabeza anterior sera la cola, incluso si la lista esta vacia.
    tail_ = head_;
    while (current != nullptr) {
        // Guarda el siguiente nodo antes de invertir el enlace.
        Node* next = current->next;
        current->next = previous;
        previous = current;
        current = next;
    }
    head_ = previous;
}

void LinkedList::clear() {
    while (head_ != nullptr) {
        Node* removed = head_;
        head_ = head_->next;
        delete removed;
    }
    // La lista vacia debe poder reutilizarse.
    tail_ = nullptr;
    size_ = 0;
}

std::size_t LinkedList::size() const {
    return size_;
}

bool LinkedList::empty() const {
    return size_ == 0;
}

std::string LinkedList::to_string() const {
    std::ostringstream result;
    result << '[';
    for (Node* current = head_; current != nullptr; current = current->next) {
        // La coma solo aparece entre elementos.
        if (current != head_) {
            result << ", ";
        }
        result << current->value;
    }
    result << ']';
    return result.str();
}
