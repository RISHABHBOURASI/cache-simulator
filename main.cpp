int main() {
    int cacheSize, blockSize, assoc, numAccesses, address;

    cout << "Enter Cache Size (bytes): ";
    cin >> cacheSize;
    cout << "Enter Block Size (bytes): ";
    cin >> blockSize;
    cout << "Enter Associativity (1=Direct, N=Set-Assoc, Full=All lines): ";
    cin >> assoc;

    CacheSimulator sim(cacheSize, blockSize, assoc);

    cout << "Enter number of memory accesses: ";
    cin >> numAccesses;

    cout << "Enter memory addresses (decimal):\n";
    for (int i = 0; i < numAccesses; i++) {
        cin >> address;
        sim.accessMemory(address);
    }

    sim.displayStats();
    return 0;
}
