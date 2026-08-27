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

#include "Stack.cpp"

#endif // STACK_H
