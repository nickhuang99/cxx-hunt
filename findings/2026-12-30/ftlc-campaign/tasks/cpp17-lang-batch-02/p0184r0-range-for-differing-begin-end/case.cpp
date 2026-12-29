// P0184R0: Differing begin and end types in range-based for (C++17)
// The desugaring uses a separate type for end(): auto&& __end = end-expr;
#include <cstdio>

struct Sentinel {
    int* p;
    bool operator!=(const Sentinel& o) const { return p != o.p; }
};

struct It {
    int* p;
    int  operator*() const { return *p; }
    It&  operator++() { ++p; return *this; }
    bool operator!=(const Sentinel& s) const { return p != s.p; }
};

struct Range {
    int data[4] = {10, 20, 30, 40};
    It       begin() { return It{data}; }
    Sentinel end()   { return Sentinel{data + 4}; }   // type differs from begin()
};

int main() {
    int sum = 0;
    for (int x : Range{}) sum += x;
    std::printf("sum=%d\n", sum);
    Range r;
    int prod = 1;
    for (int x : r) prod *= x;
    std::printf("prod=%d\n", prod);
    return 0;
}
