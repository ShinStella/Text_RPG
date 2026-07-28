#pragma once
#include <iostream>
#include <algorithm>
#include <vector>
#include "Item.h"

using namespace std;

inline bool compareByName(const Item& a, const Item& b)
{
    return a.getName().compare(b.getName()) < 0 ? true : false;
};

inline bool compareByPrice(const Item& a, const Item& b)
{
    return a.getPrice() < b.getPrice();
};

template<typename T>
class Inventory
{
private:
    T* items;
    int capacity;
    int size;
    int emptyBottle;

public:
    Inventory() {
        capacity = 10;
        size = 0;
        emptyBottle = 0;
        items = new T[capacity]{};
    };

    ~Inventory() {
        delete[] items;
    };

    // 복사 생성자
    Inventory(const Inventory& other) {
        capacity = other.capacity;
        size = other.size;
        emptyBottle = other.emptyBottle;

        items = new T[capacity];

        for (int i = 0; i < size; i++)
        {
            items[i] = other.items[i];
        }
    };

    // 복사 대입 연산자
    Inventory& operator=(const Inventory& other) {
        if (this == &other) // 자기 자신 대입 방지
        {
            return *this; // a = b = c 와 같은 연쇄 대입을 위함
        }

        capacity = other.capacity;
        size = other.size;
        emptyBottle = other.emptyBottle;

        delete[] items;

        items = new T[capacity];

        for (int i = 0; i < size; i++)
        {
            items[i] = other.items[i];
        }

        return *this;
    }

    void AddItem(T item);
    void RemoveItem(int index);
    void PrintAllItems();
    void Resize(int newCapacity);
    void SortItemsByName();
    void SortItemsByPrice();
    void SetEmptyBottle(int bottleChange);

    const T& GetItem(int index) const;
    const int GetCapacity() const;
    const int GetSize() const;
    const int GetEmptyBottle() const;
};

template<typename T>
void Inventory<T>::AddItem(T item)
{
    items[size] = item;
    size += 1;

    cout << "    -> Adding item... (" << size << "/" << capacity;

    if (size == capacity)
    {
        cout << " full)" << endl;
        Resize(capacity * 2);
    }
    else
    {
        cout << ")" << endl;
        cout << "        -> Item added" << endl;
    }
}

template<typename T>
void Inventory<T>::RemoveItem(int index)
{
    for (int i = index; i < size - 1; i++)
    {
        items[i] = items[i + 1];
    }

    size -= 1;
}

template<typename T>
void Inventory<T>::PrintAllItems()
{
    int number{};

    cout << "[ Inventory (" << size << " / " << capacity << ") ]" << endl;

    for (int index = 0; index < size; index++)
    {
        number = index + 1;
        cout << number << ". ";
        items[index].printInfo();
    }
}

template<typename T>
inline void Inventory<T>::Resize(int newCapacity)
{
    cout << "        -> Inventory auto-expanded! (" << capacity << " -> " << newCapacity << ")" << endl;
    cout << "        -> Item added" << endl;
    
    capacity = newCapacity;

    T* newItems = new T[capacity];

    for (int i = 0; i < size; i++)
    {
        newItems[i] = items[i];
    }

    delete[] items;
    items = newItems; // 둘이 같은 배열을 가리킴

    // newItems 변수는 사라짐. 가리키던 배열은 남아있음
}

template<typename T>
inline void Inventory<T>::SortItemsByName()
{
    int number{};

    sort(items, items + size, compareByName);

    cout << "[ Inventory sorted by name ]" << endl;

    for (int index = 0; index < size; index++)
    {
        number = index + 1;
        cout << number << ". ";
        items[index].printInfo();
    }
}

template<typename T>
inline void Inventory<T>::SortItemsByPrice()
{
    int number{};

    sort(items, items + size, compareByPrice);

    cout << "[ Inventory sorted by price ]" << endl;

    for (int index = 0; index < size; index++)
    {
        number = index + 1;
        cout << number << ". ";
        items[index].printInfo();
    }
}

template<typename T>
inline void Inventory<T>::SetEmptyBottle(int bottleChange)
{
    emptyBottle += bottleChange;
}

template<typename T>
const T& Inventory<T>::GetItem(int index) const
{
    return items[index];
}

template<typename T>
const int Inventory<T>::GetCapacity() const
{
    return capacity;
}

template<typename T>
const int Inventory<T>::GetSize() const
{
    return size;
}

template<typename T>
inline const int Inventory<T>::GetEmptyBottle() const
{
    return emptyBottle;
}
