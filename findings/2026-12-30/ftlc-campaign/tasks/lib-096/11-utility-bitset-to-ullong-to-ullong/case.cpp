#include <bitset>
#include <cstdio>
int main() {
    std::bitset<8> b(0xA5u);
    unsigned long long v = b.to_ullong();
    std::printf("v=%llu\n", v);
    return 0;
}
