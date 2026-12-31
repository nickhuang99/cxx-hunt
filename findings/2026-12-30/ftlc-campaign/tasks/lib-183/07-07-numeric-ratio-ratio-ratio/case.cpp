#include <ratio>
#include <cstdio>
int main() {
    typedef std::ratio<1, 1000> milli; typedef std::ratio<2, 4> half;
    std::printf("milli=%ld/%ld half=%ld/%ld\n", (long)milli::num, (long)milli::den, (long)half::num, (long)half::den);
    return 0;
}
