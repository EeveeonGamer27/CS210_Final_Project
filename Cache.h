//
// Created by jamis on 4/29/2025.
//

#ifndef CACHE_H
#define CACHE_H

#include <cstddef> //size_t
#include <stdexcept> //std::out of range
#include <utility> // std::move
#include <string>
using namespace std;

template<typename T>
class Cache {
    struct Node {
        string city;
        string country;
        int population;
        Node* next;
        Node(T&& value, T&& value2, int value3) : city(value), country(value2), population(value3), next(nullptr) {}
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
    void push(T&& value, T&& value2, int value3);
    void push(T&& value, T&& value2, T&& value3);
    int find(T&& value, T&& value2);
    void pop();
    void front();
    void rear();
    void showAll();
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
void Cache<T>::push(T&& value, T&& value2, int value3) {
  Node* newNode = new Node(std::move(value), std::move(value2), value3);
  if (empty()) {
    front_ = rear_ = newNode;
  } else {
    rear_->next = newNode;
    rear_ = newNode;
    }
    ++size_;
    if (size_ > 10) {
        front_ = front_->next;
        --size_;
    }
}

template<typename T>
void Cache<T>::push(T&& value, T&& value2, T&& value3) {
    int cityPop = stoi(value3);
    Node* newNode = new Node(std::move(value), std::move(value2), cityPop);
    if (empty()) {
        front_ = rear_ = newNode;
    } else {
        rear_->next = newNode;
        rear_ = newNode;
    }
    ++size_;
}

template<typename T>
int Cache<T>::find(T&& value, T&& value2) {
    for (Node* temp = front_; temp != nullptr; temp = temp->next) {
        if (temp->city == value && temp->country == value2) {
            return temp->population;
        }
    }
    //cout << "City not found, maybe check your spelling?" << endl;
    return -1;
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
void Cache<T>::front() {
    if (empty()) {
        throw std::out_of_range("Queue is empty, cannot front!");
    }
    cout << front_->city << " - " << front_->country << " - " << front_->population << endl << endl;
}
template<typename T>
void Cache<T>::rear() {
    if (empty()) {
        throw std::out_of_range("Queue is empty, cannot rear!");
    }
    cout << rear_->city << " - " << rear_->country << " - " << rear_->population << endl << endl;
}

template<typename T>
void Cache<T>::showAll() {
    if (empty()) {
        cout << "Cache is empty, cannot show anything!" << endl << endl;
        return;
    }
    for (Node* temp = front_; temp != nullptr; temp = temp->next) {
        cout << temp->city << " - " << temp->country << " - " << temp->population << endl;
    }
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