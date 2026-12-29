// P1949R7: C++ identifiers follow UAX #31 (XID_Start / XID_Continue), NFC normalized.
#include <cstdio>
int caf\u00e9 = 1;            // U+00E9: XID_Continue; "café"
int \u53d8\u91cf = 2;         // U+53D8 U+91CF: CJK ideographs, XID_Start; "变量"
int \u03b1_\u03b2 = 3;       // Greek alpha / beta: XID_Start
int \u03c0 = 4;               // U+03C0 pi
int main() {
    std::printf("%d %d %d %d\n", caf\u00e9, \u53d8\u91cf, \u03b1_\u03b2, \u03c0);
    return 0;
}
