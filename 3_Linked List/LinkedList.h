#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <cstddef>

template <typename T>
class LinkedList {
private:
    // TODO: add node/members

public:
    LinkedList() {}
    ~LinkedList() {}

    bool isEmpty() const {
        return true;
    }

    int size() const {
        return 0;
    }

    void insert(const T& item) {
        // TODO: implement insert
    }

    bool remove(const T& item) {
        // TODO: implement remove
        return false;
    }
};

#endif
