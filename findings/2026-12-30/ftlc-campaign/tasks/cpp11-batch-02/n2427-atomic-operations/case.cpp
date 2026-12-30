// N2427 Atomic operations — case.cpp (-std=c++11 -O0)
#include <cstdio>
#include <cstdint>
#include <atomic>

int main() {
  std::atomic<int> ai(10);
  int exp = 10;
  bool ok = ai.compare_exchange_strong(exp, 20);
  int old = ai.fetch_add(5);
  int oldx = ai.exchange(7);
  int prev = ai++;
  int prev2 = ++ai;
  printf("cas=%d exp=%d old=%d oldx=%d inc=%d,%d now=%d\n",
         (int)ok, exp, old, oldx, prev, prev2, ai.load());

  // atomic_flag: test_and_set / clear
  std::atomic_flag fl = ATOMIC_FLAG_INIT;
  bool f1 = fl.test_and_set();
  bool f2 = fl.test_and_set();
  fl.clear();
  bool f3 = fl.test_and_set();
  printf("flag=%d,%d,%d\n", (int)f1, (int)f2, (int)f3);

  // atomic address: atomic<T*> arithmetic
  int arr[4] = {1, 2, 3, 4};
  std::atomic<int*> ap(arr);
  ap.fetch_add(2);
  printf("ap=%d\n", *ap.load());

  // atomic<long> + explicit memory order
  std::atomic<long> al(0);
  al.store(123, std::memory_order_relaxed);
  long v = al.load(std::memory_order_relaxed);
  long oldv = al.fetch_sub(23, std::memory_order_seq_cst);
  printf("relaxed=%ld old=%ld now=%ld\n", v, oldv, al.load());

  // compare_exchange_weak (one attempt; value only, no retry assertion)
  std::atomic<int> cw(50);
  int expect = 50;
  bool wok = cw.compare_exchange_weak(expect, 60);
  printf("weak_ok_atomic_effect=%d val=%d\n", (int)wok, cw.load());

  // atomic<bool>
  std::atomic<bool> ab(true);
  bool expect_b = true;
  bool swapped = ab.compare_exchange_strong(expect_b, false);
  printf("ab=%d,%d\n", (int)swapped, (int)ab.load());

  // is_lock_free (value only printed as int, not asserted)
  printf("lockfree_int=%d size=%zu\n", (int)ai.is_lock_free(), sizeof(std::atomic<int>));
  return 0;
}
