#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <string>
#include <vector>
#include <utility>
using namespace std;

template <typename T>
class HashTable
{
private:
    struct Node
    {
        string key;
        T value;
        Node* next;

        Node(const string& k, const T& v)
        {
            key = k;
            value = v;
            next = nullptr;
        }
    };

    vector<Node*> buckets;
    size_t itemCount = 0;

    size_t hashFunction(const string& key) const
    {
        size_t hash = 0;

        for (unsigned char ch : key)
        {
            hash = (hash * 31 + ch) % buckets.size();
        }

        return hash;
    }

public:
    explicit HashTable(size_t capacity = 20011)
        : buckets(capacity, nullptr)
    {
    }

    ~HashTable()
    {
        clear();
    }

    HashTable(const HashTable&) = delete;
    HashTable& operator=(const HashTable&) = delete;

    bool insert(const string& key, const T& value)
    {
        size_t index = hashFunction(key);

        for (Node* cur = buckets[index]; cur; cur = cur->next)
        {
            if (cur->key == key)
            {
                cur->value = value;
                return false;
            }
        }

        Node* node = new Node(key, value);

        node->next = buckets[index];
        buckets[index] = node;

        ++itemCount;

        return true;
    }

    T* find(const string& key)
    {
        size_t index = hashFunction(key);

        for (Node* cur = buckets[index]; cur; cur = cur->next)
        {
            if (cur->key == key)
                return &cur->value;
        }

        return nullptr;
    }

    const T* find(const string& key) const
    {
        size_t index = hashFunction(key);

        for (Node* cur = buckets[index]; cur; cur = cur->next)
        {
            if (cur->key == key)
                return &cur->value;
        }

        return nullptr;
    }

    bool remove(const string& key)
    {
        size_t index = hashFunction(key);

        Node* cur = buckets[index];
        Node* prev = nullptr;

        while (cur)
        {
            if (cur->key == key)
            {
                if (prev)
                    prev->next = cur->next;
                else
                    buckets[index] = cur->next;

                delete cur;
                --itemCount;

                return true;
            }

            prev = cur;
            cur = cur->next;
        }

        return false;
    }

    vector<T> getAll() const
    {
        vector<T> result;
        result.reserve(itemCount);

        for (Node* head : buckets)
        {
            for (Node* cur = head; cur; cur = cur->next)
            {
                result.push_back(cur->value);
            }
        }

        return result;
    }

    size_t size() const
    {
        return itemCount;
    }

    bool isEmpty() const
    {
        return itemCount == 0;
    }

    void clear()
    {
        for (Node*& head : buckets)
        {
            while (head)
            {
                Node* next = head->next;
                delete head;
                head = next;
            }
        }

        itemCount = 0;
    }
};

#endif