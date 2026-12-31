#include <ratio>
#include <cstdio>
int main() {
    typedef std::ratio<6, 4> r;
    std::printf("num=%ld den=%ld\n", (long)r::num, (long)r::den);
    return 0;
}
