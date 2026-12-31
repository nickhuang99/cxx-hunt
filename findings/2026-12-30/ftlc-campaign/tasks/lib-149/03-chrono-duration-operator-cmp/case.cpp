#include <chrono>
#include <cstdio>
int main() {
    using namespace std::chrono;
    seconds a(1), b(2); milliseconds m(1500);
    printf("%d%d%d%d%d%d %d\n", (int)(a == seconds(1)), (int)(a != b), (int)(a < b),
           (int)(a <= b), (int)(b > a), (int)(b >= a), (int)(a < m));
    return 0;
}
