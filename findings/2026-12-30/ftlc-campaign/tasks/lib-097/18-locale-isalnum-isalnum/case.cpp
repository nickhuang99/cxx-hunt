#include <locale>
#include <cstdio>
int main() {
    std::locale loc = std::locale::classic();
    std::printf("a=%d space=%d digit=%d\\n", (int)std::isalnum('a', loc), (int)std::isalnum(' ', loc), (int)std::isalnum('7', loc));
    return 0;
}
