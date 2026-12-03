#pragma once
#include <vector>

int hashFunction(int key, int tableSize);
std::vector<int> bucketCounts(const std::vector<int>& keys, int tableSize);
void printBuckets(const std::vector<int>& counts);
