#include <chrono>
#include <type_traits>
#include <cstdio>
int main() {
    using namespace std::chrono;
    typedef std::common_type<time_point<system_clock, seconds>, time_point<system_clock, milliseconds> >::type C;
    printf("%d %lld\n", (int)std::is_same<C::duration, milliseconds>::value, (long long)C::period::num);
    return 0;
}
