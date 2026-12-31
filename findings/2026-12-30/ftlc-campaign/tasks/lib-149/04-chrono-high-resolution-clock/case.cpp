#include <chrono>
#include <cstdio>
int main() {
    using namespace std::chrono;
    typedef high_resolution_clock C;
    C::time_point t1 = C::now(), t2 = C::now();
    printf("%d %lld %lld %d\n", (int)(C::period::num == 1), (long long)C::period::den,
           (long long)(t1 <= t2), (int)(t2.time_since_epoch().count() >= 0));
    return 0;
}
