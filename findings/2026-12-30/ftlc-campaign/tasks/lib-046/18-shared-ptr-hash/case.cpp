// std::hash<std::shared_ptr> (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/shared_ptr/hash.html
#include <memory>
#include <functional>
#include <cstdio>
int main(){ auto p = std::make_shared<int>(1); std::hash<std::shared_ptr<int>> h;
  printf("%d\n", (int)(h(p) == h(p))); return 0; }
