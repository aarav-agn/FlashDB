#include <iostream>
#include <fstream>
#include <string>
#include <vector>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cout << "Usage: ./sst_dump <filename>\n";
        return 1;
    }

    std::string filename = argv[1];
    std::ifstream inFile(filename, std::ios::binary);

    if (!inFile) {
        std::cerr << "Error: Cannot open " << filename << "\n";
        return 1;
    }

    std::cout << "🔍 Scanning SSTable: " << filename << "\n";
    std::cout << "--------------------------------------\n";

    size_t keyLen, valLen;
    int count = 0;

    // While we can read a "Key Length", keep going
    while (inFile.read(reinterpret_cast<char*>(&keyLen), sizeof(keyLen))) {
        // 1. Read Key
        std::string key(keyLen, '\0');
        inFile.read(&key[0], keyLen);

        // 2. Read Value Length
        inFile.read(reinterpret_cast<char*>(&valLen), sizeof(valLen));

        // 3. Read Value
        std::string value(valLen, '\0');
        inFile.read(&value[0], valLen);

        // Print first 5 and last 5 entries to avoid spamming terminal
        if (count < 5 || count > 99995) {
            std::cout << "[" << count << "] Key: " << key << " | Value: " << value << "\n";
        }
        count++;
    }

    std::cout << "--------------------------------------\n";
    std::cout << "✅ Total Records Recovered: " << count << "\n";
    
    return 0;
}