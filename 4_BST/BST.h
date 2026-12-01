
#ifndef BST_H
#define BST_H

#include <cstddef>

template <typename T>
class BST {
private:
    struct Node {
        T data;
        Node* left;
        Node* right;
        Node(const T& val) : data(val), left(NULL), right(NULL) {}
    };

    Node* root;
    int count;

    // Prevent shallow copying of raw pointers
    BST(const BST&);
    BST& operator=(const BST&);

    Node* insertNode(Node* node, const T& item, bool& inserted) {
        if (node == NULL) {
            inserted = true;
            return new Node(item);
        }
        if (item < node->data) {
            node->left = insertNode(node->left, item, inserted);
        } else if (node->data < item) {
            node->right = insertNode(node->right, item, inserted);
        }
        return node;
    }

    bool searchNode(Node* node, const T& item) const {
        if (node == NULL) return false;
        if (item < node->data) return searchNode(node->left, item);
        if (node->data < item) return searchNode(node->right, item);
        return true;
    }

    Node* findMin(Node* node) const {
        while (node != NULL && node->left != NULL) {
            node = node->left;
        }
        return node;
    }

    Node* removeNode(Node* node, const T& item, bool& removed) {
        if (node == NULL) return NULL;

        if (item < node->data) {
            node->left = removeNode(node->left, item, removed);
        } else if (node->data < item) {
            node->right = removeNode(node->right, item, removed);
        } else {
            removed = true;
            if (node->left == NULL && node->right == NULL) {
                delete node;
                return NULL;
            }
            if (node->left == NULL) {
                Node* temp = node->right;
                delete node;
                return temp;
            }
            if (node->right == NULL) {
                Node* temp = node->left;
                delete node;
                return temp;
            }
            Node* successor = findMin(node->right);
            node->data = successor->data;
            bool dummy = false;
            node->right = removeNode(node->right, successor->data, dummy);
        }
        return node;
    }

    void clearNode(Node* node) {
        if (node == NULL) return;
        clearNode(node->left);
        clearNode(node->right);
        delete node;
    }

    template <typename Func>
    void inOrderNode(Node* node, Func visit) const {
        if (node == NULL) return;
        inOrderNode(node->left, visit);
        visit(node->data);
        inOrderNode(node->right, visit);
    }

public:
    BST() : root(NULL), count(0) {}

    ~BST() {
        clear();
    }

    bool isEmpty() const {
        return count == 0;
    }

    int size() const {
        return count;
    }

    void insert(const T& item) {
        bool inserted = false;
        root = insertNode(root, item, inserted);
        if (inserted) count++;
    }

    bool search(const T& item) const {
        return searchNode(root, item);
    }

    bool remove(const T& item) {
        bool removed = false;
        root = removeNode(root, item, removed);
        if (removed) count--;
        return removed;
    }

    void clear() {
        clearNode(root);
        root = NULL;
        count = 0;
    }

    template <typename Func>
    void inOrder(Func visit) const {
        inOrderNode(root, visit);
    }

    template <typename Func>
    void forEach(Func visit) const {
        inOrderNode(root, visit);
    }
};

#endif
