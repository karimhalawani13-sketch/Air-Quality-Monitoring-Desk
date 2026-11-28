#ifndef QUEUE_H
#define QUEUE_H

#include <cstddef>

template <typename T>
class Queue {
private:
    struct Node {
        T data;
        Node* next;
        Node(const T& val) : data(val), next(NULL) {}
    };

    Node* frontPtr;
    Node* rearPtr;
    int count;

    // Prevent shallow copying of raw pointers
    Queue(const Queue&);
    Queue& operator=(const Queue&);

public:
    Queue() : frontPtr(NULL), rearPtr(NULL), count(0) {}

    ~Queue() {
        clear();
    }

    bool isEmpty() const {
        return count == 0;
    }

    int size() const {
        return count;
    }

    void enqueue(const T& item) {
        Node* newNode = new Node(item);
        if (isEmpty()) {
            frontPtr = rearPtr = newNode;
        } else {
            rearPtr->next = newNode;
            rearPtr = newNode;
        }
        count++;
    }

    bool dequeue(T& out) {
        if (isEmpty()) return false;
        Node* temp = frontPtr;
        out = temp->data;
        frontPtr = frontPtr->next;
        if (frontPtr == NULL) {
            rearPtr = NULL;
        }
        delete temp;
        count--;
        return true;
    }

    bool peek(T& out) const {
        if (isEmpty()) return false;
        out = frontPtr->data;
        return true;
    }

    void clear() {
        while (frontPtr != NULL) {
            Node* temp = frontPtr;
            frontPtr = frontPtr->next;
            delete temp;
        }
        rearPtr = NULL;
        count = 0;
    }

    template <typename Func>
    void forEach(Func visit) const {
        Node* cur = frontPtr;
        while (cur != NULL) {
            visit(cur->data);
            cur = cur->next;
        }
    }
};

#endif
