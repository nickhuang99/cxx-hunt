#include <cwctype>
#include <cstdio>
int main() {
    std::printf("alpha=%d digit=%d upper=%d\n",
        (int)(std::iswalpha(L'a') != 0), (int)(std::iswdigit(L'7') != 0), (int)(std::towupper(L'a') == L'A'));
    return 0;
}
