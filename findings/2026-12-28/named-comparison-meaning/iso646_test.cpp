// What ISO646 alternative tokens exist?  <iso646.h> maps: and and_eq bitand bitor compl not not_eq or or_eq xor xor_eq
// There is NO relational alternative (no lt/gt/le/ge/eq/ne).
#include <iso646.h>
int main() {
    int a = 1, b = 2;
    volatile int ok = (a and b) || (a bitand b) || (a bitor b) || (a xor b) || (not a) || (a not_eq b);
    (void)ok;
    // a lt b   // <- does not compile (see iso646_lt.cpp): error: expected ')' before 'lt'
    return 0;
}
