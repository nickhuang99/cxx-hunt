#include <chrono>
#include <type_traits>
#include <cstdio>
int main() {
    using namespace std::chrono;
    typedef std::common_type<time_point<system_clock, seconds>, time_point<system_clock, milliseconds> >::type CT;
    bool same = std::is_same<CT, time_point<system_clock, milliseconds> >::value;
    std::printf("same=%d\n", (int)same);
    return 0;
}
