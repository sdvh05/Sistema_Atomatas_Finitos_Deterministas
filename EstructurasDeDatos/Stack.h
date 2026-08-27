#ifndef STACK_H
#define STACK_H

#include "Node.h"

template <typename T>
class Stack
{
public:
    Stack();
    Stack(const Stack<T>& other);
    Stack<T>& operator=(const Stack<T>& other);
    ~Stack();

    void Push(const T& value);
    bool Pop(T& outValue);
    bool Peek(T& outValue) const;
    void Clear();

    int Count() const;
    bool IsEmpty() const;

private:
    Node<T>* top;
    int count;

    void CopyFrom(const Stack<T>& other);
    void DeleteAll();
};

//IMPLEMENTACION:
//----------------------------------------------------------------------------------------------------------

template <typename T>
Stack<T>::Stack()
    : top(nullptr), count(0)
{
}

template <typename T>
Stack<T>::Stack(const Stack<T>& other)
    : top(nullptr), count(0)
{
    CopyFrom(other);
}

template <typename T>
Stack<T>& Stack<T>::operator=(const Stack<T>& other)
{
    if (this != &other)
    {
        DeleteAll();
        CopyFrom(other);
    }
    return *this;
}

template <typename T>
Stack<T>::~Stack()
{
    DeleteAll();
}

template <typename T>
void Stack<T>::CopyFrom(const Stack<T>& other)
{
    if (other.count == 0)
    {
        return;
    }

    struct Helper
    {
        static void CopyRecursive(Node<T>* node, Stack<T>* target)
        {
            if (node == nullptr)
            {
                return;
            }
            CopyRecursive(node->Next, target);
            target->Push(node->Value);
        }
    };

    Helper::CopyRecursive(other.top, this);
}

template <typename T>
void Stack<T>::DeleteAll()
{
    Node<T>* current = top;
    while (current != nullptr)
    {
        Node<T>* toDelete = current;
        current = current->Next;
        delete toDelete;
    }
    top = nullptr;
    count = 0;
}

template <typename T>
void Stack<T>::Push(const T& value)
{
    Node<T>* newNode = new Node<T>(value);
    newNode->Next = top;
    top = newNode;
    count++;
}

template <typename T>
bool Stack<T>::Pop(T& outValue)
{
    if (top == nullptr)
    {
        return false;
    }

    Node<T>* toDelete = top;
    outValue = top->Value;
    top = top->Next;
    delete toDelete;
    count--;
    return true;
}

template <typename T>
bool Stack<T>::Peek(T& outValue) const
{
    if (top == nullptr)
    {
        return false;
    }
    outValue = top->Value;
    return true;
}

template <typename T>
void Stack<T>::Clear()
{
    DeleteAll();
}

template <typename T>
int Stack<T>::Count() const
{
    return count;
}

template <typename T>
bool Stack<T>::IsEmpty() const
{
    return count == 0;
}

#endif
