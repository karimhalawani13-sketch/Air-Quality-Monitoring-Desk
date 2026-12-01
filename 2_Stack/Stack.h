#ifndef STACK_H
#define STACK_H

#include <cstddef>

template <typename T>
class Stack {
private:
    struct Node {
        T data;
        Node* next;
        Node(const T& val) : data(val), next(NULL) {}
    };

    Node* topPtr;
    int count;

    // Prevent shallow copying of raw pointers
    Stack(const Stack&);
    Stack& operator=(const Stack&);

public:
    Stack() : topPtr(NULL), count(0) {}

    ~Stack() {
        clear();
    }

    bool isEmpty() const {
        return count == 0;
    }

    int size() const {
        return count;
    }

    void push(const T& item) {
        Node* newNode = new Node(item);
        newNode->next = topPtr;
        topPtr = newNode;
        count++;
    }

    bool pop(T& out) {
        if (isEmpty()) return false;
        Node* temp = topPtr;
        out = temp->data;
        topPtr = topPtr->next;
        delete temp;
        count--;
        return true;
    }

    bool peek(T& out) const {
        if (isEmpty()) return false;
        out = topPtr->data;
        return true;
    }

    void clear() {
        while (topPtr != NULL) {
            Node* temp = topPtr;
            topPtr = topPtr->next;
            delete temp;
        }
        count = 0;
    }

    template <typename Func>
    void forEach(Func visit) const {
        Node* cur = topPtr;
        while (cur != NULL) {
            visit(cur->data);
            cur = cur->next;
        }
    }
};

#endif
