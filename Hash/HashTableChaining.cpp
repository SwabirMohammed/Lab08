#include "HashTableChaining.h"
#include "HashFunctions.h"

#include <iomanip>
#include <iostream>
#include <stdexcept>

HashTableChaining::HashTableChaining(int tableSize) : count(0)
{
    if (tableSize <= 0)
        throw std::invalid_argument("table size must be positive");
    table.resize(tableSize);
}

bool HashTableChaining::insert(int key)
{
    if (key < 0 || search(key))
        return false;
    table[hashFunction(key, size())].push_back(key);
    ++count;
    return true;
}

bool HashTableChaining::search(int key) const
{
    if (key < 0)
        return false;
    const auto& chain = table[hashFunction(key, size())];
    for (int value : chain)
        if (value == key)
            return true;
    return false;
}

int HashTableChaining::longestChain() const
{
    int longest = 0;
    for (const auto& chain : table)
        if (static_cast<int>(chain.size()) > longest)
            longest = static_cast<int>(chain.size());
    return longest;
}

bool HashTableChaining::remove(int key)
{
    if (!search(key))
        return false;
    table[hashFunction(key, size())].remove(key);
    --count;
    return true;
}

int HashTableChaining::size() const
{
    return static_cast<int>(table.size());
}

int HashTableChaining::keyCount() const
{
    return count;
}

double HashTableChaining::loadFactor() const
{
    return static_cast<double>(count) / size();
}

void HashTableChaining::printTable() const
{
    for (int i = 0; i < size(); ++i) {
        std::cout << std::setw(4) << i << ':';
        bool first = true;
        for (int key : table[i]) {
            std::cout << (first ? " " : " -> ") << key;
            first = false;
        }
        std::cout << '\n';
    }
}
