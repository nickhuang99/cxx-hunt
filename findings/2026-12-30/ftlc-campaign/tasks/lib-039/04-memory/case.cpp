// memory library (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory.html
#include <memory>
#include <cstdio>
int main(){ auto u = std::make_unique<int>(7); auto s = std::make_shared<int>(3); std::shared_ptr<int> s2 = s;
  printf("%d %d %ld\n", *u, *s2, (long)s.use_count()); return 0; }
