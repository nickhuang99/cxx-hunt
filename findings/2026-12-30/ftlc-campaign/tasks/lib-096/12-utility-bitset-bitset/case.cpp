#include <bitset>
#include <cstdio>
int main() {
    std::bitset<8> b;
    b.set(1); b.set(3);
    std::printf("count=%d bit1=%d bit0=%d any=%d\n", (int)b.count(), (int)b.test(1), (int)b.test(0), (int)b.any());
    return 0;
}
