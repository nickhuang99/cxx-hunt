#include <chrono>
#include <cstdio>
int main() {
    using namespace std::chrono;
    typedef system_clock C;
    time_point<C> t = time_point<C>() + seconds(10);
    time_point<C> u = t - milliseconds(2500);
    std::printf("eq=%d diff=%ld\n", (int)(t > u), (long)duration_cast<milliseconds>(t - u).count());
    return 0;
}
