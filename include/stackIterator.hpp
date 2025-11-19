#pragma once

#include <cstddef>
#include <iterator>
#include <stdexcept>
#include "stack_fwd.hpp"

template<typename T>
class StackIterator {
    using Node = typename Stack<T>::Node;

private:
    Node* current;

public:

    using value_type = T;
    using reference = T&;
    using pointer = T*;
    using difference_type = std::ptrdiff_t;
    using iterator_category = std::forward_iterator_tag;

    StackIterator(Node* ptr) : current(ptr) {}

    T& operator*() {
        if (current == nullptr) {
            throw std::underflow_error("Iterator points to null");
        } 
        return current->value;
    }

    const T& operator*() const {
        if (current == nullptr) {
            throw std::underflow_error("Iterator points to null");
        }
        return current->value;
    }

    T* operator->() {
        return &(**this);
    }

    const T* operator->() const {
        return &(**this);
    }

    StackIterator& operator++() {
        if (current != nullptr) {
            current = current->next;
        }
        return *this;
    }

    StackIterator operator++(int) {
        StackIterator tmp = *this;
        ++(*this);
        return tmp;
    }

    bool operator==(const StackIterator& other) const {
        return current == other.current;
    }

    bool operator!=(const StackIterator& other) const {
        return current != other.current;
    }

};
