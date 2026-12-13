#ifndef QUEUE_H
#define QUEUE_H

#include <cstddef>
#include <stdexcept>
#include <utility>

template <typename T>
class Queue {
public:
    Queue() : front_(nullptr), back_(nullptr), size_(0) {}
    ~Queue() { clear(); }
    Queue(const Queue& other) : Queue() {
        // Libera las copias parciales si falla una reserva o copia.
        try {
            for (const Node* node = other.front_; node != nullptr; node = node->next)
                push(node->value);
        } catch (...) {
            clear();
            throw;
        }
    }
    Queue& operator=(const Queue& other) {
        // Copia antes de intercambiar para conservar el estado ante errores.
        Queue copy(other);
        std::swap(front_, copy.front_);
        std::swap(back_, copy.back_);
        std::swap(size_, copy.size_);
        return *this;
    }
    void push(const T& value) {
        Node* node = new Node{value, nullptr};
        if (back_ == nullptr) front_ = node;
        else back_->next = node;
        back_ = node;
        ++size_;
    }
    void pop() {
        if (empty()) throw std::out_of_range("pop() en cola vacia");
        Node* removed = front_;
        front_ = front_->next;
        delete removed;
        --size_;
        // El ultimo nodo eliminado deja ambos extremos vacios.
        if (front_ == nullptr) back_ = nullptr;
    }
    T& front() {
        if (empty()) throw std::out_of_range("front() en cola vacia");
        return front_->value;
    }
    const T& front() const {
        if (empty()) throw std::out_of_range("front() en cola vacia");
        return front_->value;
    }
    T& back() {
        if (empty()) throw std::out_of_range("back() en cola vacia");
        return back_->value;
    }
    const T& back() const {
        if (empty()) throw std::out_of_range("back() en cola vacia");
        return back_->value;
    }
    std::size_t size() const { return size_; }
    bool empty() const { return size_ == 0; }
    void clear() {
        while (front_ != nullptr) {
            Node* removed = front_;
            front_ = front_->next;
            delete removed;
        }
        back_ = nullptr;
        size_ = 0;
    }
private:
    struct Node { T value; Node* next; };
    Node* front_;
    Node* back_;
    std::size_t size_;
};
#endif
