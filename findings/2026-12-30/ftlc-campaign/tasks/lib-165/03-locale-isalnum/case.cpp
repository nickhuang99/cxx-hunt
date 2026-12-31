#include <locale>
#include <cstdio>
int main() {
    std::locale cl = std::locale::classic();
    std::printf("a=%d 1=%d sp=%d facet=%d\n", (int)std::isalnum('a', cl), (int)std::isalnum('1', cl),
                (int)std::isalnum(' ', cl), (int)std::use_facet<std::ctype<char> >(cl).is(std::ctype_base::alpha, 'z'));
    return 0;
}
