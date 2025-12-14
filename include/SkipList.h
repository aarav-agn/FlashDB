#pragma once
#include <vector>
#include <string>
#include <optional>
#include <random>
#include <memory>
#include <iostream>
#include <fstream> // Required for file I/O

// Standard probability for coin flip in Skip List
constexpr float P = 0.5;
constexpr int MAX_LEVEL = 16;

struct Node {
    std::string key;
    std::string value;
    std::vector<std::shared_ptr<Node>> forward;

    Node(std::string k, std::string v, int level) 
        : key(k), value(v), forward(level + 1, nullptr) {}
};

class SkipList {
private:
    std::shared_ptr<Node> head;
    int level;
    std::mt19937 gen;
    std::uniform_real_distribution<> dis;

public:
    SkipList() : level(0), gen(std::random_device{}()), dis(0.0, 1.0) {
        head = std::make_shared<Node>("", "", MAX_LEVEL);
    }

    int randomLevel() {
        int lvl = 0;
        while (dis(gen) < P && lvl < MAX_LEVEL) {
            lvl++;
        }
        return lvl;
    }

    void insert(const std::string& key, const std::string& value) {
        std::vector<std::shared_ptr<Node>> update(MAX_LEVEL + 1);
        auto current = head;

        for (int i = level; i >= 0; i--) {
            while (current->forward[i] && current->forward[i]->key < key) {
                current = current->forward[i];
            }
            update[i] = current;
        }

        int newLevel = randomLevel();
        if (newLevel > level) {
            for (int i = level + 1; i <= newLevel; i++) {
                update[i] = head;
            }
            level = newLevel;
        }

        auto newNode = std::make_shared<Node>(key, value, newLevel);
        for (int i = 0; i <= newLevel; i++) {
            newNode->forward[i] = update[i]->forward[i];
            update[i]->forward[i] = newNode;
        }
    }

    std::optional<std::string> search(const std::string& key) {
        auto current = head;
        for (int i = level; i >= 0; i--) {
            while (current->forward[i] && current->forward[i]->key < key) {
                current = current->forward[i];
            }
        }
        current = current->forward[0];

        if (current && current->key == key) {
            return current->value;
        }
        return std::nullopt;
    }

    // 💾 NEW: Dump Memory to Disk (SSTable Format)
    void flush(const std::string& filename) {
        std::ofstream outFile(filename, std::ios::binary);
        if (!outFile) {
            std::cerr << "Error: Could not open file " << filename << "\n";
            return;
        }

        auto current = head->forward[0]; // Start at the first real node
        int count = 0;
        
        while (current) {
            // Binary Format: [KeySize][Key][ValSize][Value]
            size_t keyLen = current->key.size();
            size_t valLen = current->value.size();

            outFile.write(reinterpret_cast<const char*>(&keyLen), sizeof(keyLen));
            outFile.write(current->key.data(), keyLen);
            outFile.write(reinterpret_cast<const char*>(&valLen), sizeof(valLen));
            outFile.write(current->value.data(), valLen);

            current = current->forward[0];
            count++;
        }
        outFile.close();
        std::cout << "💾 Flushed " << count << " keys to " << filename << "\n";
    }
};