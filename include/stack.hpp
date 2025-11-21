#pragma once

#include <cstddef>
#include <memory>
#include <memory_resource>
#include <stdexcept>
#include "stackIterator.hpp"

template<typename T>
class Stack {
public:
    struct Node {
        T value;
        Node* next;

        Node(const T& v, Node* n): value(v), next(n) {}
    };

private:
    Node* top_;
    std::size_t size_;
    std::pmr::polymorphic_allocator<Node> alloc_;

    friend class StackIterator<T>;

public:
    using value_type = T;

    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;
    
    Stack(std::pmr::memory_resource* res) noexcept
       : top_(nullptr), size_(0), alloc_(res) {} 

       
    void push(const T& value) {
        Node* new_node = alloc_.allocate(1);

        // вызываем construct c элементами констрктора Node 
        std::allocator_traits<decltype(alloc_)>::construct(
            alloc_, new_node, value, top_
        );

        top_ = new_node;
        size_++;
    }

    void pop() {
        if (empty()) {
            throw std::underflow_error("Stack is empty");
        }
        Node* old_top_ = top_;
        top_ = old_top_->next;

        // уничтожаем содержимое узла
        std::allocator_traits<decltype(alloc_)>::destroy(alloc_, old_top_);

        // освобождаем память
        alloc_.deallocate(old_top_, 1);

        size_--;
    }

    T& top() {
        if (empty()) {
            throw std::underflow_error("Stack is empty");
        }

        return top_->value;
    }

    const T& top() const {
        if (empty()) {
            throw std::underflow_error("Stack is empty");
        }
        return top_->value;
    }

    bool empty() const {
        return (size_ == 0);
    }

    std::size_t size() const {
        return size_;
    }

    Node* topNode() const { return top_;}

    using Iterator = StackIterator<T>;
    Iterator begin() { return Iterator(top_); }
    Iterator end() { return Iterator(nullptr); }

    Iterator begin() const { return Iterator(top_); }
    Iterator end() const { return Iterator(nullptr); }
    
};
