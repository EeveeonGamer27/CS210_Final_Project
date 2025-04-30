//
// Created by jamis on 4/29/2025.
//

#ifndef CACHE_H
#define CACHE_H

#include <cstddef> //size_t
#include <stdexcept> //std::out of range
#include <utility> // std::move
#include <string>

template<typename T>
class Cache {
    struct Node {
        /*string city;
        string country;
        Node* next;
        Node(const T& value) : data(value), next(nullptr) {}
        Node(T&& value) : data(std::move(value)), next(nullptr) {}*/
        T data;
        Node* next;
        Node(const T& data) : data(data), next(nullptr) {}
        Node(T&& value) : data(std::move(value)), next(nullptr) {}
    };
    Node* front_;
    Node* rear_;
    size_t size_;
public:
    Cache() : front_(nullptr), rear_(nullptr), size_(0) {}
    Cache(const Cache&) = delete;
    Cache& operator=(const Cache&) = delete;
    Cache(Cache&& other) noexcept;
    Cache& operator = (Cache&& other) noexcept;
    ~Cache();

    void push(const T& value);
    void push(T&& value);
    void pop();
    T& front();
    T& front() const;
    size_t size() const;
    bool empty() const;
    void clear();
};

template<typename T>
Cache<T>::Cache(Cache&& other) noexcept : front_(other.front_),rear_(other.rear_),size_(other.size_) {
    other.front_ = other.rear_ = nullptr;
    other.size_ = 0;
}

template<typename T>
Cache<T>& Cache<T>::operator = (Cache&& other) noexcept {
    if (this != &other) {
        clear();
        front_ = other.front_;
        rear_ = other.rear_;
        size_ = other.size_;
        other.front_ = other.rear_ = nullptr;
        other.size_ = 0;
    }
    return *this;
}

template<typename T>
Cache<T>::~Cache() {
    clear();
}

template<typename T>
void Cache<T>::push(const T& value) {
    Node* newNode = new Node(value);
    if (empty()) {
        front_ = rear_ = newNode;
    } else {
        rear_->next = newNode;
        rear_ = newNode;
    }
    ++size_;
}

template<typename T>
void Cache<T>::pop() {
    if (empty()) {
        throw std::out_of_range("Queue is empty, cannot pop!");
    }
    Node* temp = front_;
    front_ = front_->next;
    if (front_ == nullptr) {
        rear_ = nullptr;
    }
    delete temp;
    --size_;
}

template<typename T>
T& Cache<T>::front() {
    if (empty()) {
        throw std::out_of_range("Queue is empty, cannot front!");
    }
    return front_->data;
}

template<typename T>
bool Cache<T>::empty() const {
    return size_ == 0;
}

template<typename T>
size_t Cache<T>::size() const {
    return size_;
}

template<typename T>
void Cache<T>::clear() {
    while (!empty()) {
        pop();
    }
}


#endif //CACHE_H