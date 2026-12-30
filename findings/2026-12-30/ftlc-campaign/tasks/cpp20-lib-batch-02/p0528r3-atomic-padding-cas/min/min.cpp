#include <atomic>
#include <cstdio>
struct Padded { char a; int b; };
int main() {
    Padded x{}; x.a = 7; x.b = 0x12345678;
    Padded y = x;
    unsigned char* p = reinterpret_cast<unsigned char*>(&y);
    for (int i = 1; i < 4; ++i) p[i] = 0xAB;   // different padding, same value
    std::atomic<Padded> at(x);
    Padded e = x;
    unsigned char* pe = reinterpret_cast<unsigned char*>(&e);
    for (int i = 1; i < 4; ++i) pe[i] = 0xCD;
    bool ok = at.compare_exchange_strong(e, y);
    std::printf("cas=%d\n", int(ok));
}
