#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include "Node.h"

template <typename T>
class LinkedList
{
public:
    LinkedList();
    LinkedList(const LinkedList<T>& other);
    LinkedList<T>& operator=(const LinkedList<T>& other);
    ~LinkedList();

    void Add(const T& value);
    bool Remove(const T& value);
    bool RemoveAt(int index);
    bool Contains(const T& value) const;
    int IndexOf(const T& value) const;
    T& Get(int index) const;
    void Clear();

    int Count() const;
    bool IsEmpty() const;

    Node<T>* GetFirstNode() const;

private:
    Node<T>* head;
    Node<T>* tail;
    int count;

    void CopyFrom(const LinkedList<T>& other);
    void DeleteAll();
};

//IMPLEMENTACION:
//-----------------------------------------------------------------------------------------------------------------------------
template <typename T>
LinkedList<T>::LinkedList()
    : head(nullptr), tail(nullptr), count(0)
{
}

template <typename T>
LinkedList<T>::LinkedList(const LinkedList<T>& other)
    : head(nullptr), tail(nullptr), count(0)
{
    CopyFrom(other);
}

template <typename T>
LinkedList<T>& LinkedList<T>::operator=(const LinkedList<T>& other)
{
    if (this != &other)
    {
        DeleteAll();
        CopyFrom(other);
    }
    return *this;
}

template <typename T>
LinkedList<T>::~LinkedList()
{
    DeleteAll();
}

template <typename T>
void LinkedList<T>::CopyFrom(const LinkedList<T>& other)
{
    Node<T>* current = other.head;
    while (current != nullptr)
    {
        Add(current->Value);
        current = current->Next;
    }
}

template <typename T>
void LinkedList<T>::DeleteAll()
{
    Node<T>* current = head;
    while (current != nullptr)
    {
        Node<T>* toDelete = current;
        current = current->Next;
        delete toDelete;
    }
    head = nullptr;
    tail = nullptr;
    count = 0;
}

template <typename T>
void LinkedList<T>::Add(const T& value)
{
    Node<T>* newNode = new Node<T>(value);

    if (head == nullptr)
    {
        head = newNode;
        tail = newNode;
    }
    else
    {
        tail->Next = newNode;
        tail = newNode;
    }

    count++;
}

template <typename T>
bool LinkedList<T>::Remove(const T& value)
{
    Node<T>* current = head;
    Node<T>* previous = nullptr;

    while (current != nullptr)
    {
        if (current->Value == value)
        {
            if (previous == nullptr)
            {
                head = current->Next;
            }
            else
            {
                previous->Next = current->Next;
            }

            if (current == tail)
            {
                tail = previous;
            }

            delete current;
            count--;
            return true;
        }

        previous = current;
        current = current->Next;
    }

    return false;
}

template <typename T>
bool LinkedList<T>::RemoveAt(int index)
{
    if (index < 0 || index >= count)
    {
        return false;
    }

    Node<T>* current = head;
    Node<T>* previous = nullptr;
    int i = 0;

    while (i < index)
    {
        previous = current;
        current = current->Next;
        i++;
    }

    if (previous == nullptr)
    {
        head = current->Next;
    }
    else
    {
        previous->Next = current->Next;
    }

    if (current == tail)
    {
        tail = previous;
    }

    delete current;
    count--;
    return true;
}

template <typename T>
bool LinkedList<T>::Contains(const T& value) const
{
    return IndexOf(value) != -1;
}

template <typename T>
int LinkedList<T>::IndexOf(const T& value) const
{
    Node<T>* current = head;
    int index = 0;

    while (current != nullptr)
    {
        if (current->Value == value)
        {
            return index;
        }
        current = current->Next;
        index++;
    }

    return -1;
}

template <typename T>
T& LinkedList<T>::Get(int index) const
{
    Node<T>* current = head;
    int i = 0;

    while (i < index && current != nullptr)
    {
        current = current->Next;
        i++;
    }

    // Nota: en un entorno de produccion aqui se lanzaria una excepcion
    // si current == nullptr (indice fuera de rango). Se asume uso valido
    // por parte del resto del sistema (siempre se valida Count() antes).
    return current->Value;
}

template <typename T>
void LinkedList<T>::Clear()
{
    DeleteAll();
}

template <typename T>
int LinkedList<T>::Count() const
{
    return count;
}

template <typename T>
bool LinkedList<T>::IsEmpty() const
{
    return count == 0;
}

template <typename T>
Node<T>* LinkedList<T>::GetFirstNode() const
{
    return head;
}

#endif
