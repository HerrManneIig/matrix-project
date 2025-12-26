#pragma once

template <typename T>
class List {
public:
    virtual ~List() {}
    
    // Метод добавления элемента в конец
    virtual void add(const T& item) = 0;
    
    // Метод добавления элемента в позицию n
    virtual void insert(int index, const T& item) = 0;
    
    // Метод удаления элемента из позиции n
    virtual void removeAt(int index) = 0;
    
    // Метод взятия текущего количества элементов
    virtual int size() const = 0;
    
    // Оператор доступа по индексу
    virtual T& operator[](int index) = 0;
    virtual const T& operator[](int index) const = 0;
    
    // Очистка списка
    virtual void clear() = 0;
    
    // Проверка на пустоту
    virtual bool empty() const = 0;
};
