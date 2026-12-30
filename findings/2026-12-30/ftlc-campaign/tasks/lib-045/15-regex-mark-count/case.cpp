// std::basic_regex::mark_count (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/regex/basic_regex/mark_count.html
#include <regex>
#include <cstdio>
int main(){ std::regex re("(a)(b(c))"); printf("%zu\n", re.mark_count()); return 0; }
