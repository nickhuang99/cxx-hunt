#include <chrono>
#include <cstdio>
int main() {
    using namespace std::chrono;
    typedef steady_clock C;
    C::time_point t1 = C::now(), t2 = C::now();
    printf("%d %d %d\n", (int)C::is_steady, (int)(t1 <= t2), (int)(C::duration::period::num == 1));
    return 0;
}
