#include <atomic>
#include <cstdio>
int main(){
  std::atomic<int> a(10);
  int p = std::atomic_fetch_min(&a, 3);
  std::printf("p=%d now=%d\n", p, a.load());
}
