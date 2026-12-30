// std::format is C++20 ([format]); under -std=c++17 <format> / std::format must not be usable
#include <format>
#include <string>
#include <cstdio>
int main() { std::string x = std::format("{}", 42); std::printf("[%s]\n", x.c_str()); return 0; }
