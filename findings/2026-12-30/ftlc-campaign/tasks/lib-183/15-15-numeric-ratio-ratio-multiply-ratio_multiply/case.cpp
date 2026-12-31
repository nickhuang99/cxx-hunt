#include <ratio>
#include <cstdio>
int main() {
    typedef std::ratio_multiply<std::ratio<2, 3>, std::ratio<3, 4>>::type s;
    std::printf("%ld/%ld\n", (long)s::num, (long)s::den);
    return 0;
}
