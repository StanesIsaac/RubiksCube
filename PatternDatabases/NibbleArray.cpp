//
// Created by Stanes Isaac on 11-12-2026.
//

#include "NibbleArray.h"
#include <bits/stdc++.h>
using namespace std;

NibbleArray::NibbleArray(size_t size, uint8_t val): size(size), arr(size/2+1,val) {};
uint8_t NibbleArray::get(size_t pos) const {
    size_t i = pos/2;
    if (pos&1) {
        return arr[i]>>4;
    }else {
        return arr[i]&0x0F;
    }
}
void NibbleArray::set(size_t pos, uint8_t val) {
    size_t i = pos/2;
    if (pos&1) {
        arr[i]= (arr[i] & 0x0F) | (val<<4);
    }else {
        arr[i]= (arr[i] & 0xF0) | (val&0x0F);
    }
}

void NibbleArray::reset(uint8_t val) {
    fill(arr.begin(),arr.end(),val);
}

bool NibbleArray::save(const string& path) const{
    ofstream out(path, ios::binary);
    if (!out) return false;
    out.write(reinterpret_cast<const char*>(arr.data()), arr.size());
    out.close();
    return out.good();
}

bool NibbleArray::load(const string& path) {
    ifstream in = ifstream(path,ios::binary);
    if (!in) return false;
    in.read(reinterpret_cast<char*>(arr.data()),arr.size());
    in.close();
    return in.good();
}

