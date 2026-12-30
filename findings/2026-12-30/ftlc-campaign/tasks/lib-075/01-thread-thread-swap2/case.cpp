#include <thread>
#include <utility>
#include <cstdio>
int main() {
    std::thread a;
    std::thread b;
    using std::swap;
    swap(a, b);
    std::printf("joinable=%d %d\n", (int)a.joinable(), (int)b.joinable());
    return 0;
}
