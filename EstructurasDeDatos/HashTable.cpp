#ifndef HASHTABLE_CPP
#define HASHTABLE_CPP

#include "HashTable.h"

template <typename TValue>
HashTable<TValue>::HashTable(int bucketCount)
    : bucketCount(bucketCount), count(0)
{
    // Arreglo nativo de C++ (no QVector/QList): cada casilla es una
    // LinkedList propia que absorbe las colisiones por encadenamiento.
    buckets = new LinkedList<KeyValuePair<TValue>>[bucketCount];
}

template <typename TValue>
HashTable<TValue>::HashTable(const HashTable<TValue>& other)
    : buckets(nullptr), bucketCount(other.bucketCount), count(0)
{
    buckets = new LinkedList<KeyValuePair<TValue>>[bucketCount];
    CopyFrom(other);
}

template <typename TValue>
HashTable<TValue>& HashTable<TValue>::operator=(const HashTable<TValue>& other)
{
    if (this != &other)
    {
        DeleteAll();
        delete[] buckets;
        bucketCount = other.bucketCount;
        buckets = new LinkedList<KeyValuePair<TValue>>[bucketCount];
        CopyFrom(other);
    }
    return *this;
}

template <typename TValue>
HashTable<TValue>::~HashTable()
{
    delete[] buckets;
}

template <typename TValue>
void HashTable<TValue>::CopyFrom(const HashTable<TValue>& other)
{
    for (int i = 0; i < other.bucketCount; i++)
    {
        Node<KeyValuePair<TValue>>* current = other.buckets[i].GetFirstNode();
        while (current != nullptr)
        {
            Set(current->Value.Key, current->Value.Value);
            current = current->Next;
        }
    }
}

template <typename TValue>
void HashTable<TValue>::DeleteAll()
{
    for (int i = 0; i < bucketCount; i++)
    {
        buckets[i].Clear();
    }
    count = 0;
}

// Funcion hash propia: polinomica sobre los codigos de caracter de la clave.
// h = (c0 * 31^0 + c1 * 31^1 + ... ) mod bucketCount
// No se usa qHash() ni std::hash: se recorre caracter por caracter a mano.
template <typename TValue>
int HashTable<TValue>::HashOf(const QString& key) const
{
    unsigned long acc = 0;
    const unsigned long prime = 31;

    for (int i = 0; i < key.length(); i++)
    {
        acc = acc * prime + static_cast<unsigned long>(key.at(i).unicode());
    }

    int index = static_cast<int>(acc % static_cast<unsigned long>(bucketCount));
    return index;
}

template <typename TValue>
void HashTable<TValue>::Set(const QString& key, const TValue& value)
{
    int index = HashOf(key);
    KeyValuePair<TValue> pair(key, value);

    // Buscamos si la clave ya existe en el bucket para actualizarla
    // en vez de duplicarla (busqueda manual, recorriendo el bucket).
    Node<KeyValuePair<TValue>>* current = buckets[index].GetFirstNode();
    while (current != nullptr)
    {
        if (current->Value == pair) // compara solo por Key (ver KeyValuePair)
        {
            current->Value.Value = value;
            return;
        }
        current = current->Next;
    }

    buckets[index].Add(pair);
    count++;
}

template <typename TValue>
bool HashTable<TValue>::Get(const QString& key, TValue& outValue) const
{
    int index = HashOf(key);
    KeyValuePair<TValue> probe(key, TValue());

    Node<KeyValuePair<TValue>>* current = buckets[index].GetFirstNode();
    while (current != nullptr)
    {
        if (current->Value == probe)
        {
            outValue = current->Value.Value;
            return true;
        }
        current = current->Next;
    }

    return false;
}

template <typename TValue>
bool HashTable<TValue>::ContainsKey(const QString& key) const
{
    TValue dummy;
    return Get(key, dummy);
}

template <typename TValue>
bool HashTable<TValue>::Remove(const QString& key)
{
    int index = HashOf(key);
    KeyValuePair<TValue> probe(key, TValue());

    bool removed = buckets[index].Remove(probe);
    if (removed)
    {
        count--;
    }
    return removed;
}

template <typename TValue>
void HashTable<TValue>::Clear()
{
    DeleteAll();
}

template <typename TValue>
int HashTable<TValue>::Count() const
{
    return count;
}

template <typename TValue>
bool HashTable<TValue>::IsEmpty() const
{
    return count == 0;
}

template <typename TValue>
LinkedList<QString> HashTable<TValue>::GetAllKeys() const
{
    LinkedList<QString> keys;
    for (int i = 0; i < bucketCount; i++)
    {
        Node<KeyValuePair<TValue>>* current = buckets[i].GetFirstNode();
        while (current != nullptr)
        {
            keys.Add(current->Value.Key);
            current = current->Next;
        }
    }
    return keys;
}

template <typename TValue>
LinkedList<KeyValuePair<TValue>> HashTable<TValue>::GetAllEntries() const
{
    LinkedList<KeyValuePair<TValue>> entries;
    for (int i = 0; i < bucketCount; i++)
    {
        Node<KeyValuePair<TValue>>* current = buckets[i].GetFirstNode();
        while (current != nullptr)
        {
            entries.Add(current->Value);
            current = current->Next;
        }
    }
    return entries;
}

#endif // HASHTABLE_CPP
