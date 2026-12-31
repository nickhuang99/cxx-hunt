#include <ratio>
#include <cstdio>
int main() {
    typedef std::ratio_add<std::ratio<1, 3>, std::ratio<1, 6>>::type s;
    std::printf("%ld/%ld\n", (long)s::num, (long)s::den);
    return 0;
}
