#include <atomic>
#include <cstdio>
int main() {
  std::atomic<double> d{1.5};
  std::atomic<float> f{2.5f};
  double expect = 1.5;
  bool ok = d.compare_exchange_strong(expect, 3.25);
  double prev = d.exchange(4.5);
  double add = d.fetch_add(1.0);
  printf("ok=%d prev=%.2f add=%.2f now=%.2f f=%.2f\n", (int)ok, prev, add, d.load(), f.load());
  return (ok && prev == 3.25 && add == 4.5 && d.load() == 5.5) ? 0 : 1;
}
