#include <bitset>
#include <cstdio>
int main() {
    std::bitset<32> b(0xDEADBEEFu);
    unsigned long v = b.to_ulong();
    std::printf("v=%lx\n", v);
    return 0;
}
