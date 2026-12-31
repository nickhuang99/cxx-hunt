#include <chrono>
#include <cstdio>
int main() {
    std::chrono::seconds s(3);
    printf("%lld\n", (long long)s.count());
    return 0;
}
