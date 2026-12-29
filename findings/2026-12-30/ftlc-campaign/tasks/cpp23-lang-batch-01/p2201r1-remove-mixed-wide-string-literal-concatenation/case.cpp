// P2201R1: Removing mixed wide string literal concatenation (C++23)
// Why: concatenating a narrow ordinary string literal with a wide one
// (L"a" "b") was undefined until C++11, then conditionally-supported, and
// C++23 removes it — any other combination of adjacent string literal kinds
// is ill-formed. This case is the valid side: same-kind concatenation still
// works and produces the expected text.
#include <cstdio>

int main() {
    const char* narrow = "a" "b" "c";        // ordinary + ordinary
    const wchar_t* wide = L"x" L"y";         // wide + wide
    std::printf("%s %d %lc%lc\n", narrow, (int)(sizeof(wide)/sizeof(*wide)),
                wide[0], wide[1]);
    // negative probe (ill-formed since C++23): const wchar_t* p = L"w" " n";
    // see repro_mixed_wide_concat.cpp
    return 0;
}
