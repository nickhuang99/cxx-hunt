#include <atomic>
#include <cstdio>
int main() {
    std::atomic<int> a(10);
    int old = std::atomic_fetch_min(a, 4);
    std::printf("old=%d new=%d\n", old, a.load());
    return 0;
}
