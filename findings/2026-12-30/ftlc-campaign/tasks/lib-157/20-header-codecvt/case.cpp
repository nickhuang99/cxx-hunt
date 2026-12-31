#include <codecvt>
#include <locale>
#include <cstdio>
int main() {
    std::codecvt_utf8<wchar_t> cv;
    printf("%d\n", (int)(cv.max_length() > 0));
    return 0;
}
