#include <atomic>
#include <cstdio>
int main(){ std::atomic<unsigned> a{7u};
  unsigned old = a.fetch_max(9u, std::memory_order_seq_cst);
  printf("%u %u\n", old, a.load()); }
