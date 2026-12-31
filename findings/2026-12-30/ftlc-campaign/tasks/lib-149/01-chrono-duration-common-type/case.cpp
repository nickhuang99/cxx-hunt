#include <chrono>
#include <type_traits>
#include <cstdio>
int main() {
    using namespace std::chrono;
    typedef std::common_type<seconds, milliseconds>::type C1;
    typedef std::common_type<duration<int>, duration<double> >::type C2;
    printf("%d %d %lld %lld\n", (int)std::is_same<C1, milliseconds>::value,
           (int)std::is_same<C2::rep, double>::value, (long long)C1::period::num, (long long)C1::period::den);
    return 0;
}
