#pragma once
#include <vector>
#include <string>
#include <functional> // For std::hash
#include <iostream>

class BloomFilter {
private:
    std::vector<bool> bitArray;
    int size;

    // We simulate 3 hash functions using std::hash + salts
    size_t hash1(const std::string& key) { return std::hash<std::string>{}(key) % size; }
    size_t hash2(const std::string& key) { return std::hash<std::string>{}(key + "_salt1") % size; }
    size_t hash3(const std::string& key) { return std::hash<std::string>{}(key + "_salt2") % size; }

public:
    // Initialize with size (e.g., 10x the number of elements)
    BloomFilter(int size) : size(size) {
        bitArray.resize(size, false);
    }

    void add(const std::string& key) {
        bitArray[hash1(key)] = true;
        bitArray[hash2(key)] = true;
        bitArray[hash3(key)] = true;
    }

    // Returns TRUE if key *might* exist
    // Returns FALSE if key *definitely* does not exist
    bool possiblyContains(const std::string& key) {
        return bitArray[hash1(key)] && 
               bitArray[hash2(key)] && 
               bitArray[hash3(key)];
    }
};