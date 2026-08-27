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
    int IndexOf(const T& value) const;  // -1 si no existe
    T& Get(int index) const;
    void Clear();

    int Count() const;
    bool IsEmpty() const;


    Node<T>* GetFirstNode() const; //getHead()

private:
    Node<T>* head;
    Node<T>* tail;
    int count;

    void CopyFrom(const LinkedList<T>& other);
    void DeleteAll();
};

#include "LinkedList.cpp"

#endif // LINKEDLIST_H
