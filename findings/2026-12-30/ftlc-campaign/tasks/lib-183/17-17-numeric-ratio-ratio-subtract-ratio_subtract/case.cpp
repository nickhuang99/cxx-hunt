#include <ratio>
#include <cstdio>
int main() {
    typedef std::ratio_subtract<std::ratio<1, 2>, std::ratio<1, 3>>::type s;
    std::printf("%ld/%ld\n", (long)s::num, (long)s::den);
    return 0;
}
