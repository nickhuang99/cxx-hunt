#include <chrono>
#include <cstdio>
int main() {
    using namespace std::chrono;
    system_clock::time_point tp = system_clock::from_time_t(1000);
    std::time_t back = system_clock::to_time_t(tp);
    printf("%d %d %d\n", (int)system_clock::is_steady, (int)(back == 1000), (int)(tp.time_since_epoch() == seconds(1000)));
    return 0;
}
