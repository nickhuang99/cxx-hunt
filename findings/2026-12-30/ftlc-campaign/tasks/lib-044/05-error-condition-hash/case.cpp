// std::hash<std::error_condition> (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/error/error_condition/hash.html
#include <system_error>
#include <functional>
#include <cstdio>
int main(){ std::error_condition e1(2, std::generic_category()), e2(2, std::generic_category());
  std::hash<std::error_condition> h; printf("%d %d\n", (int)(h(e1) == h(e2)), (int)(e1 == e2)); return 0; }
