#include <bitset>
#include <cstdio>
int main() {
    std::bitset<64> b(0x0123456789ABCDEFull);
    unsigned long long v = b.to_ullong();
    std::printf("v=%llx\n", v);
    return 0;
}
