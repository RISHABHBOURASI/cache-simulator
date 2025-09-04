class CacheSimulator {
private:
    int cacheSize;     // total cache size in bytes
    int blockSize;     // size of each block
    int associativity; // number of lines per set
    int numSets;
    vector<list<int>> cache; // each set holds tags (LRU managed)

    int hits, misses;

public:
    CacheSimulator(int cSize, int bSize, int assoc) {
        cacheSize = cSize;
        blockSize = bSize;
        associativity = assoc;
        numSets = (cacheSize / blockSize) / associativity;

        cache.resize(numSets);
        hits = misses = 0;
    }

    void accessMemory(int address) {
        int blockAddr = address / blockSize;
        int setIndex = blockAddr % numSets;
        int tag = blockAddr / numSets;

        auto &set = cache[setIndex];
        auto it = find(set.begin(), set.end(), tag);

        if (it != set.end()) {
            // Hit → move to front (LRU)
            hits++;
            set.erase(it);
            set.push_front(tag);
        } else {
            // Miss → insert new block
            misses++;
            if ((int)set.size() >= associativity) {
                set.pop_back(); // evict LRU
            }
            set.push_front(tag);
        }
    }

    void displayStats() {
        cout << "\n===== Cache Simulation Results =====\n";
        cout << "Cache Size: " << cacheSize << " bytes\n";
        cout << "Block Size: " << blockSize << " bytes\n";
        cout << "Associativity: " << associativity << "-way\n";
        cout << "Number of Sets: " << numSets << "\n";
        cout << "Hits: " << hits << " | Misses: " << misses << "\n";
        double hitRate = (double)hits / (hits + misses) * 100.0;
        cout << fixed << setprecision(2);
        cout << "Hit Rate: " << hitRate << "% | Miss Rate: " << (100 - hitRate) << "%\n";
    }
};
