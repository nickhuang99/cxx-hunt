#include <mutex>
#include <cstdio>
int main() {
    std::mutex m;
    { std::lock_guard<std::mutex> g(m); }
    { std::unique_lock<std::mutex> l(m); printf("locked=%d\n", (int)l.owns_lock()); }
    return 0;
}
