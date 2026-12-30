#include <bitset>
#include <cstdio>
int main() {
    std::bitset<8> b(0x0Fu);
    std::bitset<8>::reference r = b[0];
    r = true;
    b[1] = false;
    std::printf("bit0=%d bit1=%d b=%u\n", (int)b[0], (int)b[1], (unsigned)b.to_ulong());
    return 0;
}
