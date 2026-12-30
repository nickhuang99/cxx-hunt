#include <mutex>
#include <utility>
#include <cstdio>
int main() {
    std::mutex m;
    std::unique_lock<std::mutex> a(m);
    std::unique_lock<std::mutex> b;
    using std::swap;
    swap(a, b);
    std::printf("a=%d b=%d\n", (int)a.owns_lock(), (int)b.owns_lock());
    b.unlock();
    return 0;
}
