// std::nullopt (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/optional/nullopt.html
#include <optional>
#include <cstdio>
int main(){ std::optional<int> o{1}; o = std::nullopt; printf("%d\n", (int)o.has_value()); return 0; }
