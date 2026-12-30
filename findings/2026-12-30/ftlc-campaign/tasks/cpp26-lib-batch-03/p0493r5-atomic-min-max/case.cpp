#include <atomic>
#include <cstdio>
// P0493R5: atomic maximum and minimum
int main() {
  std::atomic<int> a{5};
  int r1 = a.fetch_max(3);
  int r2 = a.fetch_min(2);
  int r3 = a.fetch_max(9, std::memory_order_acq_rel);
  int r4 = a.fetch_min(-4, std::memory_order_seq_cst);
  printf("%d %d %d %d %d\n", r1, r2, r3, r4, a.load());
  std::atomic<unsigned> u{10u};
  unsigned u1 = u.fetch_max(20u), u2 = u.fetch_min(5u);
  printf("%u %u %u\n", u1, u2, u.load());
  std::atomic<float> f{1.5f};
  float f1 = f.fetch_max(2.5f), f2 = f.fetch_min(0.5f);
  printf("%.1f %.1f %.1f\n", f1, f2, f.load());
  return 0;
}
