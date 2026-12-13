#ifndef STACK_H
#define STACK_H

#include <cstddef>
#include <stdexcept>
#include <utility>

template <typename T>
class Stack {
public:
    Stack() : top_(nullptr), size_(0) {}
    ~Stack() { clear(); }

    Stack(const Stack& other) : top_(nullptr), size_(0) {
        // Enlaza cada copia al final para conservar el orden original.
        Node** next = &top_;
        try {
            for (const Node* current = other.top_; current != nullptr; current = current->next) {
                *next = new Node{current->value, nullptr};
                next = &((*next)->next);
                ++size_;
            }
        } catch (...) {
            // El destructor no se ejecuta si falla el constructor.
            clear();
            throw;
        }
    }

    Stack& operator=(const Stack& other) {
        // Copia antes de intercambiar para conservar el estado si falla.
        Stack copy(other);
        std::swap(top_, copy.top_);
        std::swap(size_, copy.size_);
        return *this;
    }

    void push(const T& value) {
        Node* node = new Node{value, top_};
        top_ = node;
        ++size_;
    }

    void pop() {
        if (empty()) {
            throw std::out_of_range("pop() en pila vacia");
        }
        Node* removed = top_;
        top_ = top_->next;
        delete removed;
        --size_;
    }

    T& top() {
        if (empty()) {
            throw std::out_of_range("top() en pila vacia");
        }
        return top_->value;
    }

    const T& top() const {
        if (empty()) {
            throw std::out_of_range("top() en pila vacia");
        }
        return top_->value;
    }

    std::size_t size() const { return size_; }
    bool empty() const { return size_ == 0; }

    void clear() {
        while (top_ != nullptr) {
            Node* removed = top_;
            top_ = top_->next;
            delete removed;
        }
        size_ = 0;
    }

private:
    struct Node {
        T value;
        Node* next;
    };

    Node* top_;
    std::size_t size_;
};

#endif
