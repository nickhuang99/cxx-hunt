// ill-formed probe: basic_format_string's consteval constructor must reject a
// format string that is not a valid format string for the argument types.
#include <format>
#include <cstdio>
int main() { std::format_string<int> fs("{:s}"); (void)fs; return 0; }
