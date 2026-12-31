#include <shared_mutex>
#include <cstdio>
int main() {
    std::shared_mutex m;
    std::shared_lock<std::shared_mutex> a(m);
    std::shared_lock<std::shared_mutex> b;      // unowned
    swap(a, b);
    std::printf("a_owns=%d b_owns=%d\n", (int)a.owns_lock(), (int)b.owns_lock());
    return 0;
}
