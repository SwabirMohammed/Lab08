#include "HashTableOpen.h"
#include "HashFunctions.h"

#include <iomanip>
#include <iostream>
#include <stdexcept>

namespace {
int positiveModulo(long long value, int modulus)
{
    int result = static_cast<int>(value % modulus);
    return result < 0 ? result + modulus : result;
}
}

HashTableOpen::HashTableOpen(int tableSize, Mode probeMode, int r)
    : mode(probeMode), R(r), count(0)
{
    if (tableSize <= 0)
        throw std::invalid_argument("table size must be positive");
    if (r <= 0)
        throw std::invalid_argument("R must be positive");
    table.assign(tableSize, EMPTY_SLOT);
}

int HashTableOpen::hash1(int key) const
{
    return hashFunction(key, size());
}

int HashTableOpen::probeIndex(int key, int i) const
{
    const long long h = hash1(key);
    switch (mode) {
    case LINEAR:
        return positiveModulo(h + i, size());
    case QUADRATIC:
        return positiveModulo(h + static_cast<long long>(i) * i, size());
    case DOUBLE_HASH:
        return positiveModulo(h + static_cast<long long>(i) * hash2(key), size());
    }
    return static_cast<int>(h);
}

bool HashTableOpen::insert(int key, int& probes)
{
    probes = 0;
    if (key < 0)
        return false;
    for (int i = 0; i < size(); ++i) {
        const int index = probeIndex(key, i);
        ++probes;
        if (table[index] == key)
            return false;
        if (table[index] == EMPTY_SLOT) {
            table[index] = key;
            ++count;
            return true;
        }
    }
    return false;
}

bool HashTableOpen::search(int key, int& probes) const
{
    probes = 0;
    if (key < 0)
        return false;
    for (int i = 0; i < size(); ++i) {
        const int index = probeIndex(key, i);
        ++probes;
        if (table[index] == key)
            return true;
        if (table[index] == EMPTY_SLOT)
            return false;
    }
    return false;
}

int HashTableOpen::hash2(int key) const
{
    return R - key % R;
}

bool HashTableOpen::remove(int key)
{
    if (key < 0)
        return false;
    for (int i = 0; i < size(); ++i) {
        const int index = probeIndex(key, i);
        if (table[index] == key) {
            table[index] = DELETED_SLOT;
            --count;
            return true;
        }
        if (table[index] == EMPTY_SLOT)
            return false;
    }
    return false;
}

int HashTableOpen::size() const
{
    return static_cast<int>(table.size());
}

int HashTableOpen::keyCount() const
{
    return count;
}

double HashTableOpen::loadFactor() const
{
    return static_cast<double>(count) / size();
}

void HashTableOpen::printTable() const
{
    std::cout << "  slot:";
    for (int i = 0; i < size(); ++i)
        std::cout << std::setw(4) << i;
    std::cout << "\n  key :";
    for (int value : table) {
        if (value == EMPTY_SLOT)
            std::cout << "   .";
        else if (value == DELETED_SLOT)
            std::cout << "   X";
        else
            std::cout << std::setw(4) << value;
    }
    std::cout << '\n';
}

void HashTableOpen::printProbeSequence(int key) const
{
    std::vector<bool> seen(size(), false);
    int distinct = 0;
    for (int i = 0; i < size(); ++i) {
        const int index = probeIndex(key, i);
        std::cout << index << ' ';
        if (!seen[index]) {
            seen[index] = true;
            ++distinct;
        }
    }
    std::cout << "  distinct slots = " << distinct;
}
