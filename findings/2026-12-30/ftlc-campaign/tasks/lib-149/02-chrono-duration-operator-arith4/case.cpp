#include <chrono>
#include <cstdio>
int main() {
    using namespace std::chrono;
    seconds a(5); milliseconds b(1500);
    seconds s = a + duration_cast<seconds>(b);
    milliseconds d = b - milliseconds(500);
    milliseconds m = b * 2;
    milliseconds q = b / 2;
    printf("%lld %lld %lld %lld %lld\n", (long long)s.count(), (long long)d.count(),
           (long long)m.count(), (long long)q.count(), (long long)(a % seconds(2)).count());
    return 0;
}
