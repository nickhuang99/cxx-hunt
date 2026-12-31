#include <atomic>
#include <cstdio>
int main(){
  std::atomic<int> a(10);
  int p = a++;
  a += 4; a--;
  std::printf("p=%d now=%d\n", p, a.load());
}
