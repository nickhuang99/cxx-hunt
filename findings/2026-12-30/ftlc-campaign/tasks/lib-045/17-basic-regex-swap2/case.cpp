// std::swap(std::basic_regex) (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/regex/basic_regex/swap2.html
#include <regex>
#include <cstdio>
int main(){ std::regex a("a"), b("b"); swap(a, b); printf("%d\n", (int)std::regex_match(std::string("b"), a)); return 0; }
