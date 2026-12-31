#include <string_view>
#include <cstdio>
int main(){ std::string_view s = "hello"; std::printf("%zu %c\n", s.size(), s[1]); return 0; }
