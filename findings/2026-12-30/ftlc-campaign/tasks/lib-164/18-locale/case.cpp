#include <locale>
#include <cstdio>
int main() {
    std::locale def;
    std::locale cl = std::locale::classic();
    std::printf("same=%d has_comma=%d\n", (int)(def == cl), (int)std::has_facet<std::numpunct<char> >(def));
    return 0;
}
