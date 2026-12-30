#include <chrono>
#include <cstdio>
int main() {
    using namespace std::chrono;
    milliseconds a(1000), b(250);
    milliseconds c = a + b;
    milliseconds d = a - b;
    milliseconds e = b * 3;
    milliseconds f = a / 4;
    milliseconds g = a % 300;
    std::printf("c=%ld d=%ld e=%ld f=%ld g=%ld\n", (long)c.count(), (long)d.count(), (long)e.count(),
                (long)f.count(), (long)g.count());
    return 0;
}
