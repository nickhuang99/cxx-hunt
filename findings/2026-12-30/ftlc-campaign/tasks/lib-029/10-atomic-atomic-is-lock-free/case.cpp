#include <atomic>
#include <cstdio>
int main(){ std::atomic<int> a{0}; std::atomic<long long> b{0};
  std::printf("int=%d lf=%d\n", (int)std::atomic_is_lock_free(&a), (int)b.is_lock_free()); }
