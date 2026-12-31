#include <atomic>
#include <cstdio>
int main(){
  std::atomic<int> a(7);
  int x = a.load();
  a.store(9);
  std::printf("%d %d\n", x, a.load());
}
