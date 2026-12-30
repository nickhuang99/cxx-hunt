// std::nullopt_t (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/optional/nullopt_t.html
#include <optional>
#include <cstdio>
int main(){ std::optional<int> o(std::nullopt); printf("%d\n", (int)o.has_value()); return 0; }
