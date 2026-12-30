#include <chrono>
#include <cstdio>
int main() {
    using namespace std::chrono;
    seconds s(1);
    milliseconds ms(1000), ms2(1500);
    bool a = s == ms, b = s < ms2, c = ms2 > s, d = s != ms2;
    std::printf("a=%d b=%d c=%d d=%d\n", (int)a, (int)b, (int)c, (int)d);
    return 0;
}
