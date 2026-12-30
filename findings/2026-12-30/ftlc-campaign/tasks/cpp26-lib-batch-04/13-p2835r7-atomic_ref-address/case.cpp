// P2835R7 std::atomic_ref::address() (C++26)
#include <atomic>
#include <cstdio>
int main() {
  int x = 0;
  std::atomic_ref<int> r(x);
  void* p = r.address();
  *static_cast<int*>(p) = 5;
  std::printf("%d %d %d\n", (int)(p == (void*)&x), r.load(), (int)(r.address() == (void*)&x));
}
