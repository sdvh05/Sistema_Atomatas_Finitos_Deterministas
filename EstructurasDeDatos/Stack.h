#ifndef STACK_H
#define STACK_H

#include "Node.h"

// Pila (LIFO) generica implementada desde cero con nodos enlazados propios.
// Se usa, por ejemplo, para reconstruir/imprimir la traza de estados
// visitados al evaluar una cadena sobre el automata union.
template <typename T>
class Stack
{
public:
    Stack();
    Stack(const Stack<T>& other);
    Stack<T>& operator=(const Stack<T>& other);
    ~Stack();

    void Push(const T& value);
    bool Pop(T& outValue);     // saca el tope; false si estaba vacia
    bool Peek(T& outValue) const; // consulta el tope sin sacarlo
    void Clear();

    int Count() const;
    bool IsEmpty() const;

private:
    Node<T>* top;
    int count;

    void CopyFrom(const Stack<T>& other);
    void DeleteAll();
};

// ---- Implementacion (header-only: los templates deben ser
// visibles por completo en cada punto de uso) ----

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
    // Copiamos preservando el orden: recolectamos primero en un arreglo
    // temporal en el stack de llamadas (recursion) para no invertir el orden.
    if (other.count == 0)
    {
        return;
    }

    // Reconstruye recursivamente en el mismo orden (tope->fondo).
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

    // other.top es el mas reciente; recorriendo hasta el fondo y empujando
    // en reversa (desde el fondo) reproducimos el mismo orden logico.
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
