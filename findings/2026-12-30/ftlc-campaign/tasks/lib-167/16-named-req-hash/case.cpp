#include <functional>
#include <string>
#include <cstdio>
int main() {
    std::hash<int> hi;
    std::hash<std::string> hs;
    std::printf("int_eq=%d str_eq=%d str_diff=%d\n",
                (int)(hi(42) == hi(42)), (int)(hs("abc") == hs("abc")),
                (int)(hs("abc") != hs("abd")));
    return 0;
}
