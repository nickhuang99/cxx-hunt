// negative probe: the output argument must model output_iterator<const CharT&>;
// a std::string is not an output iterator.
#include <format>
#include <string>
#include <cstdio>
int main() { std::string s; std::format_to(s, "{}", 1); printf("%s\n", s.c_str()); }
