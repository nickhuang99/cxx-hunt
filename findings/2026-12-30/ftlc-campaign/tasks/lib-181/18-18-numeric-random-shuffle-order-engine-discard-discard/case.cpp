#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::shuffle_order_engine<std::minstd_rand0, 8> a(5); std::shuffle_order_engine<std::minstd_rand0, 8> b(5);
    a();
    a.discard(5);
    b();
    for (int i = 0; i < 5; ++i) b();
    bool same = true;
    for (int i = 0; i < 20; ++i) if (a() != b()) same = false;
    std::printf("discard_matches=%d\n", (int)same);
    return 0;
}
