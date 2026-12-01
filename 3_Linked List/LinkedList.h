#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <cstddef>

template <typename T>
class LinkedList {
private:
    struct Node {
        T data;
        Node* next;
        Node(const T& val) : data(val), next(NULL) {}
    };

    Node* head;
    Node* tail;
    int count;

    // Prevent shallow copying of raw pointers
    LinkedList(const LinkedList&);
    LinkedList& operator=(const LinkedList&);

public:
    LinkedList() : head(NULL), tail(NULL), count(0) {}

    ~LinkedList() {
        clear();
    }

    bool isEmpty() const {
        return count == 0;
    }

    int size() const {
        return count;
    }

    void insertFront(const T& item) {
        Node* newNode = new Node(item);
        if (isEmpty()) {
            head = tail = newNode;
        } else {
            newNode->next = head;
            head = newNode;
        }
        count++;
    }

    void insertBack(const T& item) {
        Node* newNode = new Node(item);
        if (isEmpty()) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }
        count++;
    }

    void insert(const T& item) {
        insertBack(item);
    }

    bool search(const T& item) const {
        Node* cur = head;
        while (cur != NULL) {
            if (cur->data == item) return true;
            cur = cur->next;
        }
        return false;
    }

    bool remove(const T& item) {
        if (isEmpty()) return false;

        if (head->data == item) {
            Node* temp = head;
            head = head->next;
            if (head == NULL) {
                tail = NULL;
            }
            delete temp;
            count--;
            return true;
        }

        Node* prev = head;
        Node* cur = head->next;
        while (cur != NULL) {
            if (cur->data == item) {
                prev->next = cur->next;
                if (cur == tail) {
                    tail = prev;
                }
                delete cur;
                count--;
                return true;
            }
            prev = cur;
            cur = cur->next;
        }
        return false;
    }

    void clear() {
        while (head != NULL) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
        tail = NULL;
        count = 0;
    }

    template <typename Func>
    void forEach(Func visit) const {
        Node* cur = head;
        while (cur != NULL) {
            visit(cur->data);
            cur = cur->next;
        }
    }
};

#endif
