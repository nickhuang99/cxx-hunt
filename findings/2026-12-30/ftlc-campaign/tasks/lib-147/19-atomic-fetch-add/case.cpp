#include <atomic>
#include <cstdio>
int main(){
  std::atomic<int> a(10);
  int prev = std::atomic_fetch_add(&a, 5);
  std::printf("prev=%d now=%d\n", prev, a.load());
}
