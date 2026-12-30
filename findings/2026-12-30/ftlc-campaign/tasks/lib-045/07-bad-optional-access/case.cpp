// std::bad_optional_access (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/optional/bad_optional_access.html
#include <optional>
#include <cstdio>
int main(){ std::optional<int> o; bool threw = false;
  try { (void)o.value(); } catch (const std::bad_optional_access&) { threw = true; }
  printf("%d\n", (int)threw); return 0; }
