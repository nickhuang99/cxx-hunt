#include <locale>
#include <cstdio>
#include <cctype>
int main() {
    std::locale l = std::locale::classic();
    printf("%d %d\n", (int)std::isalpha('a', l), (int)std::toupper('a', l) == 'A');
    return 0;
}
