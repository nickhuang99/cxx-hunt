#include <codecvt>
#include <locale>
#include <string>
#include <cstdio>
int main() {
    typedef std::codecvt_utf8<wchar_t> F;
    std::locale loc(std::locale::classic(), new F);
    std::wstring w; w.push_back(L'A'); w.push_back((wchar_t)0x00E9);
    std::string out(16, '\0');
    typedef std::codecvt<wchar_t, char, std::mbstate_t> C;
    const C& cvt = std::use_facet<C>(loc);
    std::mbstate_t st = std::mbstate_t();
    const wchar_t* nw = 0; char* nc = 0;
    C::result r = cvt.out(st, w.data(), w.data() + w.size(), nw, &out[0], &out[0] + out.size(), nc);
    std::printf("r=%d bytes=%d b0=%02x b1=%02x\n", (int)r, (int)(nc - &out[0]), (unsigned char)out[0], (unsigned char)out[1]);
    return 0;
}
