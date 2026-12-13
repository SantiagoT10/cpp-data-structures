#ifndef BST_H
#define BST_H

#include <cstddef>
#include <vector>

class BST {
public:
    BST();
    ~BST();
    BST(const BST& other);
    BST& operator=(const BST& other);
    bool insert(int value);
    bool contains(int value) const;
    bool remove(int value);
    int min() const;
    int max() const;
    int height() const;
    std::size_t size() const;
    bool empty() const;
    void clear();
    std::vector<int> inorder() const;
    std::vector<int> preorder() const;
    std::vector<int> postorder() const;
    std::vector<int> level_order() const;
private:
    struct Node { int value; Node* left; Node* right; };
    Node* root_;
    std::size_t size_;
    static Node* clone(const Node* node);
    static void destroy(Node* node);
    static bool insert_node(Node*& node, int value);
    static bool contains_node(const Node* node, int value);
    static bool remove_node(Node*& node, int value);
    static int height_node(const Node* node);
    static void inorder_node(const Node* node, std::vector<int>& result);
    static void preorder_node(const Node* node, std::vector<int>& result);
    static void postorder_node(const Node* node, std::vector<int>& result);
};
#endif
