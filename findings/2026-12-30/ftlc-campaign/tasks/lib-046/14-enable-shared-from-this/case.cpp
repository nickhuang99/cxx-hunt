// std::enable_shared_from_this (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/enable_shared_from_this/shared_from_this.html
#include <memory>
#include <cstdio>
struct S : std::enable_shared_from_this<S> { int v = 4; };
int main(){ auto p = std::make_shared<S>(); auto q = p->shared_from_this();
  printf("%d %ld\n", q->v, (long)p.use_count()); return 0; }
