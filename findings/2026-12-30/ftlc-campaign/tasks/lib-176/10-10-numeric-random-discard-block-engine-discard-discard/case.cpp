#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::discard_block_engine<std::ranlux24_base, 5, 2> a(11); std::discard_block_engine<std::ranlux24_base, 5, 2> b(11);
    a();
    a.discard(5);
    b();
    for (int i = 0; i < 5; ++i) b();
    bool same = true;
    for (int i = 0; i < 20; ++i) if (a() != b()) same = false;
    std::printf("discard_matches=%d\n", (int)same);
    return 0;
}
