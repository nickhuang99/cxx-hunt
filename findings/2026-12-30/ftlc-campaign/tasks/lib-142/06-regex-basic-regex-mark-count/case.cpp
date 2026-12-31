#include <regex>
#include <cstdio>
int main() {
    std::regex r("(a)(b(c))");
    std::regex plain("abc");
    std::printf("m=%d plain=%d\n", (int)r.mark_count(), (int)plain.mark_count());
    return 0;
}
