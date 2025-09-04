struct CacheLine {
    int tag;
    bool valid;
    CacheLine(int t = -1, bool v = false) : tag(t), valid(v) {}
};
