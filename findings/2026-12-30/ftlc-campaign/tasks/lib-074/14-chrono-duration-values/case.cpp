#include <chrono>
#include <cstdio>
int main() {
    long z = std::chrono::duration_values<long>::zero();
    long mn = std::chrono::duration_values<long>::min();
    long mx = std::chrono::duration_values<long>::max();
    std::printf("z=%ld min_lt=%d max_gt=%d\n", z, (int)(mn < 0), (int)(mx > 0));
    return 0;
}
