#include <atomic>
#include <cstdio>
int main() {
    std::printf("int=%d char=%d\n",
        (int)std::atomic<int>::is_always_lock_free,
        (int)std::atomic<char>::is_always_lock_free);
    std::atomic<int> x{1};
    std::printf("runtime=%d val=%d\n", (int)x.is_lock_free(), x.load());
    return 0;
}
