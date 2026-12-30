// deduction guides for std::basic_regex (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/regex/basic_regex/deduction_guides.html
#include <regex>
#include <cstdio>
int main(){ std::basic_regex re(std::string("a+")); printf("%d\n", (int)std::regex_search(std::string("caa"), re)); return 0; }
