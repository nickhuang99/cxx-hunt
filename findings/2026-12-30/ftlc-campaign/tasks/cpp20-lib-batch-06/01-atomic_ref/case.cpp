#include <atomic>
#include <cstdio>
int main(){
  alignas(std::atomic_ref<int>::required_alignment) int v = 10;
  std::atomic_ref<int> r(v);
  int old = r.fetch_add(5);
  int prev = r.exchange(30);
  int expect = 30;
  bool cas = r.compare_exchange_strong(expect, 99);
  r.store(100);
  int ld = r.load();
  std::printf("old=%d prev=%d cas=%d ld=%d v=%d\n", old, prev, (int)cas, ld, v);
  std::printf("aligned=%d lf=%d always=%d\n",
    (int)(std::atomic_ref<int>::required_alignment % alignof(int) == 0),
    (int)r.is_lock_free(), (int)std::atomic_ref<int>::is_always_lock_free);
  // C++20 wait/notify members on atomic_ref (old != value -> returns immediately)
  r.wait(99, std::memory_order_relaxed);
  r.notify_one(); r.notify_all();
  std::printf("wait_imm=1\n");
  return 0;
}
