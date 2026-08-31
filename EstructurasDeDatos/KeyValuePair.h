#ifndef KEYVALUEPAIR_H
#define KEYVALUEPAIR_H

#include <QString>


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
