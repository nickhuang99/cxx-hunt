#include <bitset>
#include <cstdio>
int main() {
    std::bitset<8> b(std::string("10100110"));
    std::printf("all=%d any=%d none=%d\n", (int)b.all(), (int)b.any(), (int)b.none());
    std::bitset<8> z;
    std::printf("zero: all=%d any=%d none=%d\n", (int)z.all(), (int)z.any(), (int)z.none());
    return 0;
}
