#include "../include/SkipList.h"
#include "../include/BloomFilter.h"
#include <iostream>
#include <chrono>

int main() {
    SkipList memTable;
    int N = 100000;
    
    // Create a Bloom Filter optimized for N elements
    // Size = N * 10 (Standard rule of thumb for low collision)
    BloomFilter filter(N * 10);

    std::cout << "🔥 FlashDB Initialized with Bloom Filter...\n";
    std::cout << "INSERTING " << N << " keys...\n";

    for (int i = 0; i < N; ++i) {
        std::string key = "key_" + std::to_string(i);
        std::string val = "val_" + std::to_string(i);
        
        memTable.insert(key, val);
        filter.add(key); // 👈 Add to filter!
    }
    
    // ---------------------------------------------------------
    // TEST 1: The "Happy Path" (Key Exists)
    // ---------------------------------------------------------
    std::string existingKey = "key_500";
    if (filter.possiblyContains(existingKey)) {
        std::cout << "\n✅ Filter says: '" << existingKey << "' MIGHT exist. Checking DB...\n";
        auto res = memTable.search(existingKey); // Check MemTable (or Disk)
        if (res) std::cout << "   -> CONFIRMED: Found value '" << *res << "'\n";
    }

    // ---------------------------------------------------------
    // TEST 2: The "Optimization" (Key Missing)
    // ---------------------------------------------------------
    std::string missingKey = "key_9999999"; // Definitely not in DB
    
    std::cout << "\n🔍 Searching for '" << missingKey << "'...\n";
    
    auto start = std::chrono::high_resolution_clock::now();

    if (!filter.possiblyContains(missingKey)) {
        // FAST PATH: Filter said NO. We didn't even touch the MemTable/Disk logic.
        std::cout << "🛑 Filter says: DEFINITELY NOT in DB. (Saved Disk I/O!)\n";
    } else {
        // SLOW PATH
        memTable.search(missingKey);
    }

    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed = end - start;
    std::cout << "⚡ Search Time: " << elapsed.count() * 1e9 << " nanoseconds\n";

    // Standard Flush to finish
    memTable.flush("data_with_bloom.sst");

    return 0;
}