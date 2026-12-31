#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::mt19937 a(7);
    std::stringstream ss; ss << a;
    std::mt19937 b; ss >> b;
    bool same = true;
    for (int i = 0; i < 100; ++i) if (a() != b()) same = false;
    std::printf("roundtrip_same=%d\n", (int)same);
    return 0;
}
