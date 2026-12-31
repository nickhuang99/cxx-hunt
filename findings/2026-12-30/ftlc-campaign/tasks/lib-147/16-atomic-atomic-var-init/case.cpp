#include <atomic>
#include <cstdio>
int main(){
  std::atomic<int> a = ATOMIC_VAR_INIT(5);
  std::printf("%d\n", a.load());
}
