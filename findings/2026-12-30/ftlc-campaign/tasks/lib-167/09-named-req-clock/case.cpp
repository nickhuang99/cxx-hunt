#include <chrono>
#include <cstdio>
int main() {
    typedef std::chrono::system_clock C;
    C::time_point t = C::now();
    C::time_point e;
    (void)t;
    (void)e;
    std::printf("steady=%d period_num=%d period_den=%d\n", (int)C::is_steady,
                (int)C::period::num, (int)C::period::den);
    return 0;
}
