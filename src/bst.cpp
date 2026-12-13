#include "bst.h"
#include "queue.h"

#include <algorithm>
#include <stdexcept>
#include <utility>

BST::BST() : root_(nullptr), size_(0) {}
BST::~BST() { clear(); }
BST::BST(const BST& other) : root_(clone(other.root_)), size_(other.size_) {}
BST& BST::operator=(const BST& other) {
    // La copia conserva la forma y protege el arbol ante errores.
    BST copy(other);
    std::swap(root_, copy.root_);
    std::swap(size_, copy.size_);
    return *this;
}
BST::Node* BST::clone(const Node* node) {
    if (node == nullptr) return nullptr;
    Node* copy = new Node{node->value, nullptr, nullptr};
    // Si falla una rama, libera la copia parcial completa.
    try {
        copy->left = clone(node->left);
        copy->right = clone(node->right);
    } catch (...) {
        destroy(copy);
        throw;
    }
    return copy;
}
void BST::destroy(Node* node) {
    if (node == nullptr) return;
    destroy(node->left);
    destroy(node->right);
    delete node;
}
bool BST::insert_node(Node*& node, int value) {
    if (node == nullptr) { node = new Node{value, nullptr, nullptr}; return true; }
    if (value == node->value) return false;
    return insert_node(value < node->value ? node->left : node->right, value);
}
bool BST::insert(int value) {
    if (!insert_node(root_, value)) return false;
    ++size_;
    return true;
}
bool BST::contains_node(const Node* node, int value) {
    if (node == nullptr) return false;
    if (node->value == value) return true;
    return contains_node(value < node->value ? node->left : node->right, value);
}
bool BST::contains(int value) const { return contains_node(root_, value); }
bool BST::remove_node(Node*& node, int value) {
    if (node == nullptr) return false;
    if (value < node->value) return remove_node(node->left, value);
    if (value > node->value) return remove_node(node->right, value);
    if (node->left == nullptr || node->right == nullptr) {
        // Enlaza el unico hijo, o nullptr si es hoja.
        Node* removed = node;
        node = node->left != nullptr ? node->left : node->right;
        delete removed;
    } else {
        // Sustituye el valor por el minimo del subarbol derecho.
        Node* successor = node->right;
        while (successor->left != nullptr) successor = successor->left;
        node->value = successor->value;
        remove_node(node->right, successor->value);
    }
    return true;
}
bool BST::remove(int value) {
    if (!remove_node(root_, value)) return false;
    --size_;
    return true;
}
int BST::min() const {
    if (empty()) throw std::out_of_range("min() en arbol vacio");
    const Node* node = root_;
    while (node->left != nullptr) node = node->left;
    return node->value;
}
int BST::max() const {
    if (empty()) throw std::out_of_range("max() en arbol vacio");
    const Node* node = root_;
    while (node->right != nullptr) node = node->right;
    return node->value;
}
int BST::height_node(const Node* node) {
    return node == nullptr ? 0 : 1 + std::max(height_node(node->left), height_node(node->right));
}
int BST::height() const { return height_node(root_); }
std::size_t BST::size() const { return size_; }
bool BST::empty() const { return size_ == 0; }
void BST::clear() { destroy(root_); root_ = nullptr; size_ = 0; }
void BST::inorder_node(const Node* node, std::vector<int>& result) {
    if (node == nullptr) return;
    inorder_node(node->left, result); result.push_back(node->value); inorder_node(node->right, result);
}
void BST::preorder_node(const Node* node, std::vector<int>& result) {
    if (node == nullptr) return;
    result.push_back(node->value); preorder_node(node->left, result); preorder_node(node->right, result);
}
void BST::postorder_node(const Node* node, std::vector<int>& result) {
    if (node == nullptr) return;
    postorder_node(node->left, result); postorder_node(node->right, result); result.push_back(node->value);
}
std::vector<int> BST::inorder() const { std::vector<int> result; inorder_node(root_, result); return result; }
std::vector<int> BST::preorder() const { std::vector<int> result; preorder_node(root_, result); return result; }
std::vector<int> BST::postorder() const { std::vector<int> result; postorder_node(root_, result); return result; }
std::vector<int> BST::level_order() const {
    std::vector<int> result;
    Queue<const Node*> pending;
    if (root_ != nullptr) pending.push(root_);
    // La cola conserva el orden de visita por niveles.
    while (!pending.empty()) {
        const Node* node = pending.front();
        pending.pop();
        result.push_back(node->value);
        if (node->left != nullptr) pending.push(node->left);
        if (node->right != nullptr) pending.push(node->right);
    }
    return result;
}
