#include <cstdio>
// P2621R3: a universal-character-name may now be formed by line splicing (and by token concatenation).
const char* spliced = "\u00\
41";                               // phase 2 splice -> \u0041 -> 'A'
int main() {
    printf("%d\n", (int)(unsigned char)spliced[0]);
    return spliced[0] == 'A' ? 0 : 1;
}
