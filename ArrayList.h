#pragma once
#include "List.h"
#include <stdexcept>

template <typename T>
class ArrayList : public List<T> {
private:
    T* data;
    int capacity;
    int itemCount;
    
    void resize(int newCapacity) {
        if (newCapacity < itemCount) {
            newCapacity = itemCount;
        }
        
        if (newCapacity == capacity) {
            return;
        }
        
        T* newData = new T[newCapacity];
        
        for (int i = 0; i < itemCount; i++) {
            newData[i] = data[i];
        }
        
        delete[] data;
        data = newData;
        capacity = newCapacity;
    }
    
public:
    ArrayList() : data(nullptr), capacity(0), itemCount(0) {}
    
    ArrayList(const ArrayList& other) 
        : data(nullptr), capacity(0), itemCount(0) {
        
        if (other.itemCount > 0) {
            capacity = other.itemCount;
            data = new T[capacity];
            itemCount = other.itemCount;
            
            for (int i = 0; i < itemCount; i++) {
                data[i] = other.data[i];
            }
        }
    }
    
    ~ArrayList() {
        delete[] data;
    }
    
    ArrayList& operator=(const ArrayList& other) {
        if (this != &other) {
            delete[] data;
            
            capacity = other.itemCount;
            data = new T[capacity];
            itemCount = other.itemCount;
            
            for (int i = 0; i < itemCount; i++) {
                data[i] = other.data[i];
            }
        }
        return *this;
    }
    
    // Реализация методов List
    void add(const T& item) override {
        if (itemCount >= capacity) {
            resize(capacity == 0 ? 4 : capacity * 2);
        }
        data[itemCount++] = item;
    }
    
    void insert(int index, const T& item) override {
        if (index < 0 || index > itemCount) {
            throw std::out_of_range("Index out of range");
        }
        
        if (itemCount >= capacity) {
            resize(capacity == 0 ? 4 : capacity * 2);
        }
        
        // Сдвигаем элементы вправо
        for (int i = itemCount; i > index; i--) {
            data[i] = data[i - 1];
        }
        
        data[index] = item;
        itemCount++;
    }
    
    void removeAt(int index) override {
        if (index < 0 || index >= itemCount) {
            throw std::out_of_range("Index out of range");
        }
        
        // Сдвигаем элементы влево
        for (int i = index; i < itemCount - 1; i++) {
            data[i] = data[i + 1];
        }
        
        itemCount--;
        
        // Уменьшаем емкость если она слишком большая
        if (itemCount > 0 && itemCount <= capacity / 4) {
            resize(capacity / 2);
        }
    }
    
    int size() const override {
        return itemCount;
    }
    
    T& operator[](int index) override {
        if (index < 0 || index >= itemCount) {
            throw std::out_of_range("Index out of range");
        }
        return data[index];
    }
    
    const T& operator[](int index) const override {
        if (index < 0 || index >= itemCount) {
            throw std::out_of_range("Index out of range");
        }
        return data[index];
    }
    
    void clear() override {
        delete[] data;
        data = nullptr;
        capacity = itemCount = 0;
    }
    
    bool empty() const override {
        return itemCount == 0;
    }
    
    int getCapacity() const { return capacity; }
};
