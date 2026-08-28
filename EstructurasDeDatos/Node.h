#ifndef NODE_H
#define NODE_H

// Nodo generico para estructuras enlazadas (LinkedList, Stack).
// No depende de ninguna coleccion nativa: solo almacena un valor
// de tipo T y un puntero crudo al siguiente nodo.
template <typename T>
class Node
{
public:
    T Value;
    Node<T>* Next;

    explicit Node(const T& value)
        : Value(value), Next(nullptr)
    {
    }
};

#endif // NODE_H
