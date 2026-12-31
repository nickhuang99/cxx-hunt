#include <locale>
#include <cstdio>
int main() {
    std::locale cl = std::locale::classic();
    std::printf("sp=%d tab=%d nl=%d a=%d\n", (int)std::isblank(' ', cl), (int)std::isblank('\t', cl),
                (int)std::isblank('\n', cl), (int)std::isblank('a', cl));
    return 0;
}
