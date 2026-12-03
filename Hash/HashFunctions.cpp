#include "HashFunctions.h"

#include <iomanip>
#include <iostream>

int hashFunction(int key, int tableSize)
{
    return key % tableSize;
}

std::vector<int> bucketCounts(const std::vector<int>& keys, int tableSize)
{
    std::vector<int> counts(tableSize, 0);
    for (int key : keys)
        ++counts[hashFunction(key, tableSize)];
    return counts;
}

void printBuckets(const std::vector<int>& counts)
{
    int used = 0;
    int most = 0;
    std::cout << "  slot :";
    for (int i = 0; i < static_cast<int>(counts.size()); ++i)
        std::cout << std::setw(3) << i;
    std::cout << "\n  count:";
    for (int count : counts) {
        std::cout << std::setw(3) << count;
        if (count > 0)
            ++used;
        if (count > most)
            most = count;
    }
    std::cout << "   used " << used << " of " << counts.size()
              << ", max " << most << '\n';
}
