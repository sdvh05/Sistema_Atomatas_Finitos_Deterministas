#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <QString>
#include "LinkedList.h"
#include "KeyValuePair.h"

template <typename TValue>
class HashTable
{
public:
    explicit HashTable(int bucketCount = 32);
    HashTable(const HashTable<TValue>& other);
    HashTable<TValue>& operator=(const HashTable<TValue>& other);
    ~HashTable();

    void Set(const QString& key, const TValue& value);
    bool Get(const QString& key, TValue& outValue) const;
    bool ContainsKey(const QString& key) const;
    bool Remove(const QString& key);
    void Clear();

    int Count() const;
    bool IsEmpty() const;

    LinkedList<QString> GetAllKeys() const;
    LinkedList<KeyValuePair<TValue>> GetAllEntries() const;

private:
    LinkedList<KeyValuePair<TValue>>* buckets;
    int bucketCount;
    int count;

    int HashOf(const QString& key) const;
    void CopyFrom(const HashTable<TValue>& other);
    void DeleteAll();
};

//Implementacion
// --------------------------------------------------------------------------------------------------------------------------------------------

template <typename TValue>
HashTable<TValue>::HashTable(int bucketCount)
    : bucketCount(bucketCount), count(0)
{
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

    Node<KeyValuePair<TValue>>* current = buckets[index].GetFirstNode();
    while (current != nullptr)
    {
        if (current->Value == pair)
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

#endif
