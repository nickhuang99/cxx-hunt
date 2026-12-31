#include <chrono>
#include <cstdio>
int main() {
    using C = std::chrono::steady_clock;
    C::time_point t = C::now();
    std::printf("period_ok=%d rep=%d\n", (int)(C::period::den > 0), (int)C::is_steady);
    (void)t;
    return 0;
}
