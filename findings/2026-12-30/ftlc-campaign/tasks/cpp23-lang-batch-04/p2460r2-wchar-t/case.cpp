// P2460R2: wchar_t is no longer required to represent distinct codes for all members of
// the largest extended character set (DR against C++98); it must still hold a wide literal.
#include <cstdio>
#include <cwchar>
#include <type_traits>
static_assert(sizeof(wchar_t) >= 2);
int main() {
    wchar_t a = L'\u732b';           // U+732B CJK
    wchar_t b = L'\u00e9';
    const wchar_t s[] = L"w\u00efde";
    std::printf("sizeof=%zu signed=%d a=%d b=%d len=%zu\n",
                sizeof(wchar_t), (int)std::is_signed<wchar_t>::value,
                (int)(a == (wchar_t)0x732B), (int)b, sizeof(s)/sizeof(s[0]) - 1);
    return 0;
}
