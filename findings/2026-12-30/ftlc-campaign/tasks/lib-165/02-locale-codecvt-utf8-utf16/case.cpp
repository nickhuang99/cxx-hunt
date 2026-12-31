#include <codecvt>
#include <locale>
#include <string>
#include <cstdio>
int main() {
    typedef std::codecvt_utf8_utf16<char16_t> F;
    std::locale loc(std::locale::classic(), new F);
    typedef std::codecvt<char16_t, char, std::mbstate_t> C;
    const C& cvt = std::use_facet<C>(loc);
    std::string src("AB");
    char16_t out[8];
    std::mbstate_t st = std::mbstate_t();
    const char* ns = 0; char16_t* no = 0;
    C::result r = cvt.in(st, src.data(), src.data() + src.size(), ns, out, out + 8, no);
    std::printf("r=%d n=%d c0=%d\n", (int)r, (int)(no - out), (int)out[0]);
    return 0;
}
