#include <bitset>
#include <cstdio>
#include <stdexcept>
int main() {
    std::bitset<8> b(0x05u);
    bool t = b.test(0);
    bool thr = false;
    try { b.test(7); } catch (const std::out_of_range&) { thr = true; }
    std::printf("t=%d thr=%d\n", (int)t, (int)thr);
    return 0;
}
