#include "../Hash/HashFunctions.h"
#include "../Hash/HashTableChaining.h"
#include "../Hash/HashTableOpen.h"

#include <iomanip>
#include <iostream>
#include <vector>

namespace {
const bool SHOW_Q6 = false;

void w8Buckets(const std::vector<int>& keys, int tableSize)
{
    std::cout << "[Q1] keys";
    for (int key : keys)
        std::cout << ' ' << key;
    std::cout << ", table size " << tableSize << ":\n";
    printBuckets(bucketCounts(keys, tableSize));
}

void w8InsertAll(const char* tag, HashTableOpen& table,
                 const std::vector<int>& keys)
{
    int total = 0;
    int most = 0;
    std::cout << tag << " probes ";
    for (int key : keys) {
        int probes = 0;
        const bool ok = table.insert(key, probes);
        std::cout << ' ' << key << ':' << probes;
        if (!ok)
            std::cout << " FAILED";
        total += probes;
        if (probes > most)
            most = probes;
    }
    std::cout << "\n" << tag << " total " << total << "  max " << most
              << "  load factor " << table.loadFactor() << '\n';
    table.printTable();
}

std::vector<int> w8RandomKeys(int n)
{
    std::vector<int> keys;
    unsigned int x = 1223;
    while (static_cast<int>(keys.size()) < n) {
        x = x * 1103515245u + 12345u;
        const int key = static_cast<int>(x >> 8) % 100000;
        bool isNew = true;
        for (int existing : keys)
            if (existing == key)
                isNew = false;
        if (isNew)
            keys.push_back(key);
    }
    return keys;
}

void w8Measure(const std::vector<int>& keys, int n)
{
    const HashTableOpen::Mode modes[] = { HashTableOpen::LINEAR,
        HashTableOpen::QUADRATIC, HashTableOpen::DOUBLE_HASH };
    std::cout << "[Q6] " << static_cast<double>(n) / 1009;
    for (HashTableOpen::Mode mode : modes) {
        HashTableOpen table(1009, mode, 97);
        int total = 0;
        int most = 0;
        int failed = 0;
        for (int i = 0; i < n; ++i) {
            int probes = 0;
            if (!table.insert(keys[i], probes))
                ++failed;
            total += probes;
            if (probes > most)
                most = probes;
        }
        std::cout << std::setw(8) << static_cast<double>(total) / n
                  << " /" << std::setw(4) << most;
        if (failed > 0)
            std::cout << " (" << failed << " failed)";
    }
    HashTableChaining chain(1009);
    for (int i = 0; i < n; ++i)
        chain.insert(keys[i]);
    std::cout << std::setw(12) << chain.longestChain() << '\n';
}
}

void runWeek08()
{
    std::cout << "--- Week 8: Hashing and Hash Tables ---\n";
    const std::ios::fmtflags oldFlags = std::cout.flags();
    const std::streamsize oldPrecision = std::cout.precision();
    std::cout << std::boolalpha << std::fixed << std::setprecision(2);

    const std::vector<int> keys = { 23, 43, 12, 56, 99, 21 };
    const std::vector<int> fives = { 15, 25, 35, 45, 55, 65 };
    const std::vector<int> elevens = { 11, 22, 33, 44, 55, 66, 77 };

    std::cout << "[Q1] hashFunction(23, 10) = " << hashFunction(23, 10)
              << "  hashFunction(23, 11) = " << hashFunction(23, 11) << '\n';
    w8Buckets(keys, 10);
    w8Buckets(keys, 11);
    w8Buckets(fives, 10);
    w8Buckets(fives, 11);

    HashTableChaining chain(11);
    for (int key : keys)
        chain.insert(key);
    bool ok = chain.insert(21);
    std::cout << "[Q2] insert(21) again = " << ok << '\n';
    chain.printTable();
    std::cout << "[Q2] search(56) = " << chain.search(56)
              << "  search(34) = " << chain.search(34) << '\n';
    std::cout << "[Q2] keys " << chain.keyCount() << "  load factor "
              << chain.loadFactor() << "  longest chain "
              << chain.longestChain() << '\n';
    const std::vector<int> many = w8RandomKeys(1000);
    const int counts[] = { 11, 22, 55, 110 };
    for (int n : counts) {
        HashTableChaining big(11);
        for (int i = 0; i < n; ++i)
            big.insert(many[i]);
        std::cout << "[Q2] " << std::setw(3) << n
                  << " keys in 11 slots: load factor " << big.loadFactor()
                  << "  longest chain " << big.longestChain() << '\n';
    }

    HashTableOpen linear(11, HashTableOpen::LINEAR);
    w8InsertAll("[Q3]", linear, keys);
    int probes = 0;
    bool found = linear.search(56, probes);
    std::cout << "[Q3] search(56) = " << found << " (" << probes << " probes)";
    found = linear.search(34, probes);
    std::cout << "  search(34) = " << found << " (" << probes << " probes)\n";
    HashTableOpen linear2(11, HashTableOpen::LINEAR);
    w8InsertAll("[Q3]", linear2, elevens);

    HashTableOpen quad(11, HashTableOpen::QUADRATIC);
    w8InsertAll("[Q4]", quad, keys);
    HashTableOpen quad2(11, HashTableOpen::QUADRATIC);
    w8InsertAll("[Q4]", quad2, elevens);
    std::cout << "[Q4] probe sequence of 77: ";
    quad2.printProbeSequence(77);
    std::cout << '\n';

    HashTableOpen dbl(11, HashTableOpen::DOUBLE_HASH);
    std::cout << "[Q5] hash2(12) = " << dbl.hash2(12)
              << "  hash2(56) = " << dbl.hash2(56)
              << "  hash2(21) = " << dbl.hash2(21) << '\n';
    w8InsertAll("[Q5]", dbl, keys);
    HashTableOpen dbl2(11, HashTableOpen::DOUBLE_HASH);
    w8InsertAll("[Q5]", dbl2, elevens);
    HashTableOpen dbl10(10, HashTableOpen::DOUBLE_HASH);
    w8InsertAll("[Q5]", dbl10, { 13, 18, 23 });
    std::cout << "[Q5] size 10, sequence of 23: ";
    dbl10.printProbeSequence(23);
    std::cout << "\n[Q5] size 11, sequence of 23: ";
    dbl.printProbeSequence(23);
    std::cout << '\n';

    if (SHOW_Q6) {
        std::cout << "[Q6]             linear     quadratic        double"
                  << "    chaining\n";
        std::cout << "[Q6] load     avg / max     avg / max     avg / max"
                  << "     longest\n";
        const int sizes[] = { 252, 505, 757, 908, 999 };
        for (int n : sizes)
            w8Measure(many, n);
    }

    // Q6 and Q7 are intentionally left out until those worksheet sections.

    std::cout.flags(oldFlags);
    std::cout.precision(oldPrecision);
}
