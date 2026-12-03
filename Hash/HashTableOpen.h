#pragma once
#include <vector>

const int EMPTY_SLOT = -1;
const int DELETED_SLOT = -2;

class HashTableOpen
{
public:
    enum Mode { LINEAR, QUADRATIC, DOUBLE_HASH };

private:
    std::vector<int> table;
    Mode mode;
    int R;
    int count;

public:
    HashTableOpen(int tableSize, Mode probeMode, int r = 7);

    int hash1(int key) const;
    int hash2(int key) const;
    int probeIndex(int key, int i) const;

    bool insert(int key, int& probes);
    bool search(int key, int& probes) const;
    bool remove(int key);

    int size() const;
    int keyCount() const;
    double loadFactor() const;
    void printTable() const;
    void printProbeSequence(int key) const;
};
