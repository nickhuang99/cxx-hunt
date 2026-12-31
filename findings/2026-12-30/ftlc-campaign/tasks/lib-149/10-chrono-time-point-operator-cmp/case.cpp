#include <chrono>
#include <cstdio>
int main() {
    using namespace std::chrono;
    time_point<system_clock, milliseconds> a(milliseconds(100)), b(milliseconds(200));
    printf("%d%d%d%d%d%d\n", (int)(a == a), (int)(a != b), (int)(a < b), (int)(a <= b), (int)(b > a), (int)(b >= a));
    return 0;
}
