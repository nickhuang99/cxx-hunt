#include <chrono>
#include <cstdio>
int main() {
    using namespace std::chrono;
    milliseconds ms = milliseconds(1500);
    seconds s = duration_cast<seconds>(ms);
    time_point<steady_clock> t0 = steady_clock::now();
    time_point<steady_clock> t1 = t0 + milliseconds(5);
    std::printf("s=%ld tdiff=%ld\n", (long)s.count(), (long)duration_cast<milliseconds>(t1 - t0).count());
    return 0;
}
