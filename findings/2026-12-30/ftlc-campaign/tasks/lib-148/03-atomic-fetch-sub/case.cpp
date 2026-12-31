#include <atomic>
#include <cstdio>
int main(){
  std::atomic<int> a(20);
  int p = std::atomic_fetch_sub(&a, 5);
  std::printf("p=%d now=%d\n", p, a.load());
}
