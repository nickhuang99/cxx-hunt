#include <cstdio>
// P1854R4: ordinary/wide string literals must be encodable in the literal's encoding; positive control.
const char* ok = "\u00e9\x41";
int main() {
    printf("%d %d\n", (int)(unsigned char)ok[0], (int)(unsigned char)ok[1]);
    return 0;
}
