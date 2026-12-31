#include <atomic>
#include <cstdio>
int main(){ std::atomic<int> a{1};
  std::printf("%d %d %d\n", (int)std::atomic_is_lock_free(&a), (int)std::atomic<int>::is_always_lock_free, (int)ATOMIC_INT_LOCK_FREE); }
