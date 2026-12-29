// P0002R1: Remove deprecated operator++(bool)  (C++17)
// C++98 deprecated ++/-- on bool; C++17 removes them (ill-formed).
// Typical usage: user-defined ++/-- still work; bool arithmetic is gone.
#include <cstdio>

struct Counter {
    int v = 0;
    void operator++()    { ++v; }        // prefix
    void operator++(int) { v += 10; }    // postfix
};

int main() {
    int i = 0;
    ++i;
    int j = ++i;
    Counter c;
    ++c;
    c++;
    std::printf("i=%d j=%d counter=%d\n", i, j, c.v);
    // bool flag = false;
    // ++flag;   // ill-formed in C++17 (see ext_inc_bool.cpp)
    return 0;
}
