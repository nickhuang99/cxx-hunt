#include <atomic>
#include <cstdio>
int main() {
    std::atomic<int> a(5);
    a.fetch_add(2);
    printf("%d %d\n", a.load(), (int)a.is_lock_free() + 1);
    return 0;
}
