// std::make_optional (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/optional/make_optional.html
#include <optional>
#include <string>
#include <cstdio>
int main(){ auto o = std::make_optional<std::string>(2, 'z'); printf("%s\n", o->c_str()); return 0; }
