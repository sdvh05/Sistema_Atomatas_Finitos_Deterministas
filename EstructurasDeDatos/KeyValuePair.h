#ifndef KEYVALUEPAIR_H
#define KEYVALUEPAIR_H

#include <QString>

// Nota de diseno: usamos QString solo como contenedor de texto (para poder
// recibir directamente lo que viene de un QLineEdit/QTableWidget). No se usa
// ninguno de sus metodos de busqueda/manipulacion (indexOf, contains, split,
// etc.) en la logica del proyecto — toda busqueda/comparacion la hacemos
// nosotros mismos caracter por caracter en HashTable::Hash().
template <typename TValue>
struct KeyValuePair
{
    QString Key;
    TValue Value;

    KeyValuePair() {}

    KeyValuePair(const QString& key, const TValue& value)
        : Key(key), Value(value)
    {
    }

    // Igualdad definida SOLO por la clave: es lo que LinkedList<T>::Contains/
    // IndexOf/Remove necesitan para que HashTable pueda ubicar una entrada
    // dentro del "bucket" (lista enlazada) donde cayo por colision.
    bool operator==(const KeyValuePair<TValue>& other) const
    {
        if (Key.length() != other.Key.length())
        {
            return false;
        }
        for (int i = 0; i < Key.length(); i++)
        {
            if (Key.at(i) != other.Key.at(i))
            {
                return false;
            }
        }
        return true;
    }
};

#endif // KEYVALUEPAIR_H
