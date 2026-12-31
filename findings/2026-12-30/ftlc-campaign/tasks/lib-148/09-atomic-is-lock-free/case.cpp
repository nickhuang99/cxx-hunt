#include <atomic>
#include <cstdio>
int main(){
  std::atomic<int> a(0);
  std::printf("%d %d\n", (int)std::atomic_is_lock_free(&a), (int)(sizeof(std::atomic<int>) == sizeof(int)));
}
