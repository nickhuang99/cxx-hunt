#include <cwchar>
#include <cstdio>
int main() {
    wchar_t* end = 0;
    unsigned long a = std::wcstoul(L"0x1f rest", &end, 0);
    unsigned long long b = std::wcstoull(L"18446744073709551615", 0, 10);
    std::printf("a=%lu rest=%ls b=%llu\n", a, end, b);
    return 0;
}
