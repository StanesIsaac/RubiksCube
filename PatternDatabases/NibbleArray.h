//
// Created by Stanes Isaac on 11-12-2026.
//

#ifndef RUBIKSCUBE_NIBBLEARRAY_H
#define RUBIKSCUBE_NIBBLEARRAY_H

#include <bits/stdc++.h>
using namespace std;

class NibbleArray {
    size_t size;
    vector<uint8_t> arr;
    public:
    NibbleArray(size_t size, uint8_t val = 0xFF);
    uint8_t get(size_t pos) const;
    void set(size_t pos,uint8_t val);
    void reset(uint8_t val = 0xFF);
    bool save(const string& path) const;
    bool load(const string& path);
};

#endif //RUBIKSCUBE_NIBBLEARRAY_H
