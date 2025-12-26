#pragma once
#include "List.h"
#include <stdexcept>

template <typename T>
class LinkedList : public List<T> {
private:
    struct Node {
        T data;
        Node* next;
        Node* prev;
        
        Node(const T& value) : data(value), next(nullptr), prev(nullptr) {}
    };
    
    Node* head;
    Node* tail;
    int count;
    
    Node* getNodeAt(int index) const {
        if (index < 0 || index >= count) {
            throw std::out_of_range("Index out of range");
        }
        
        Node* current = head;
        for (int i = 0; i < index; i++) {
            current = current->next;
        }
        return current;
    }
    
    void copyFrom(const LinkedList& other) {
        Node* current = other.head;
        while (current != nullptr) {
            add(current->data);
            current = current->next;
        }
    }
    
public:
    LinkedList() : head(nullptr), tail(nullptr), count(0) {}
    
    LinkedList(const LinkedList& other) : head(nullptr), tail(nullptr), count(0) {
        copyFrom(other);
    }
    
    ~LinkedList() {
        clear();
    }
    
    LinkedList& operator=(const LinkedList& other) {
        if (this != &other) {
            clear();
            copyFrom(other);
        }
        return *this;
    }
    
    // Реализация методов List
    void add(const T& item) override {
        Node* newNode = new Node(item);
        
        if (tail == nullptr) {
            // Список пуст
            head = tail = newNode;
        } else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
        count++;
    }
    
    void insert(int index, const T& item) override {
        if (index < 0 || index > count) {
            throw std::out_of_range("Index out of range");
        }
        
        if (index == count) {
            add(item);
            return;
        }
        
        Node* newNode = new Node(item);
        
        if (index == 0) {
            // Вставка в начало
            newNode->next = head;
            if (head != nullptr) {
                head->prev = newNode;
            }
            head = newNode;
            if (tail == nullptr) {
                tail = newNode;
            }
        } else {
            // Вставка в середину
            Node* current = getNodeAt(index);
            Node* prevNode = current->prev;
            
            prevNode->next = newNode;
            newNode->prev = prevNode;
            newNode->next = current;
            current->prev = newNode;
        }
        count++;
    }
    
    void removeAt(int index) override {
        if (index < 0 || index >= count) {
            throw std::out_of_range("Index out of range");
        }
        
        Node* toDelete = getNodeAt(index);
        
        if (toDelete->prev != nullptr) {
            toDelete->prev->next = toDelete->next;
        } else {
            head = toDelete->next;
        }
        
        if (toDelete->next != nullptr) {
            toDelete->next->prev = toDelete->prev;
        } else {
            tail = toDelete->prev;
        }
        
        delete toDelete;
        count--;
    }
    
    int size() const override {
        return count;
    }
    
    T& operator[](int index) override {
        Node* node = getNodeAt(index);
        return node->data;
    }
    
    const T& operator[](int index) const override {
        Node* node = getNodeAt(index);
        return node->data;
    }
    
    void clear() override {
        Node* current = head;
        while (current != nullptr) {
            Node* next = current->next;
            delete current;
            current = next;
        }
        head = tail = nullptr;
        count = 0;
    }
    
    bool empty() const override {
        return count == 0;
    }
};
