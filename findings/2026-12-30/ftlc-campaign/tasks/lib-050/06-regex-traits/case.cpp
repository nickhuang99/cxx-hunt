// C++ named requirement: RegexTraits (C++11) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/named_req/RegexTraits.html
#include <regex>
#include <cstdio>
int main(){ std::regex_traits<char> t; printf("%d\n", (int)(t.translate_nocase('A') == t.translate_nocase('a'))); return 0; }
