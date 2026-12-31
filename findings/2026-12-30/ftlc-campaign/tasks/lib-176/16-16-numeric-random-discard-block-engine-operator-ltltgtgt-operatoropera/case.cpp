#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::discard_block_engine<std::ranlux24_base, 5, 2> a(11);
    std::stringstream ss; ss << a;
    std::discard_block_engine<std::ranlux24_base, 5, 2> b; ss >> b;
    bool same = true;
    for (int i = 0; i < 100; ++i) if (a() != b()) same = false;
    std::printf("roundtrip_same=%d\n", (int)same);
    return 0;
}
