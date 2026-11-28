#ifndef STACK_H
#define STACK_H

#include <cstddef>

template <typename T>
class Stack {
private:
    // TODO: add stack node/members

public:
    Stack() {}
    ~Stack() {}

    bool isEmpty() const {
        return true;
    }

    int size() const {
        return 0;
    }

    void push(const T& item) {
        // TODO: implement push
    }

    bool pop(T& out) {
        // TODO: implement pop
        return false;
    }

    bool peek(T& out) const {
        // TODO: implement peek
        return false;
    }
};

#endif
