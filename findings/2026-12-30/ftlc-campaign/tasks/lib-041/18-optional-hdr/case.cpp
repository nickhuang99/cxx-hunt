// header <optional> (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/optional.html
#include <optional>
#include <cstdio>
int main(){ std::optional<int> o = 3; printf("%d %d\n", *o, (int)o.has_value()); return 0; }
