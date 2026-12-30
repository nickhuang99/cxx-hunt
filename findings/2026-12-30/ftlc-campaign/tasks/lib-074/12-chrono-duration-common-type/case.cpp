#include <chrono>
#include <type_traits>
#include <cstdio>
int main() {
    using namespace std::chrono;
    typedef std::common_type<seconds, milliseconds>::type CT;
    CT v = seconds(2) + milliseconds(500);
    std::printf("is_ms=%d v=%ld\n", (int)std::is_same<CT, milliseconds>::value, (long)v.count());
    return 0;
}
