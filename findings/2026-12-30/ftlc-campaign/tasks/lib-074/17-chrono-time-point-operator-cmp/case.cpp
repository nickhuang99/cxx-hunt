#include <chrono>
#include <cstdio>
int main() {
    using namespace std::chrono;
    typedef system_clock C;
    time_point<C> a = time_point<C>() + seconds(1);
    time_point<C> b = time_point<C>() + milliseconds(1500);
    std::printf("lt=%d le=%d gt=%d eq=%d\n", (int)(a < b), (int)(a <= b), (int)(b > a), (int)(a == b));
    return 0;
}
