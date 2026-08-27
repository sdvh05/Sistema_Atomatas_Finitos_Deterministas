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

    void Set(const QString& key, const TValue& value);   // iNsert
    bool Get(const QString& key, TValue& outValue) const; // false si no existe
    bool ContainsKey(const QString& key) const;
    bool Remove(const QString& key);
    void Clear();

    int Count() const;
    bool IsEmpty() const;

    LinkedList<QString> GetAllKeys() const;
    LinkedList<KeyValuePair<TValue>> GetAllEntries() const;

private:
    LinkedList<KeyValuePair<TValue>>* buckets; // Array de listas
    int bucketCount;
    int count;

    int HashOf(const QString& key) const;
    void CopyFrom(const HashTable<TValue>& other);
    void DeleteAll();
};

#include "HashTable.cpp"

#endif // HASHTABLE_H
