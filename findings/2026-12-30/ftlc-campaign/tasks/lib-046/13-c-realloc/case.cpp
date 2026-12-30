// std::realloc (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/c/realloc.html
#include <cstdlib>
#include <cstring>
#include <cstdio>
int main(){ void* p = std::malloc(4); std::memcpy(p, "ab\0", 3);
  p = std::realloc(p, 8); char* c = static_cast<char*>(p);
  printf("%s %d\n", c, (int)(std::realloc(p, 0) == nullptr)); std::free(p); return 0; }
