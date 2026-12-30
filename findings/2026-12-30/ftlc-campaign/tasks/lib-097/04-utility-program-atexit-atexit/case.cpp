#include <cstdlib>
#include <cstdio>
void h() { std::printf("atexit_ran\n"); }
int main() {
    int r = std::atexit(h);
    std::printf("registered=%d\n", r);
    return 0;
}
