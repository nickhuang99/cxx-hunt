// ISO646 / C++ alternative tokens: what exactly is there?
// 10 logical/bitwise + compl (~) = 11 total; NO relational alternative token exists.
#include <iso646.h>
int main() {
    int a = 1, b = 2;
    volatile int ok = (a and b) || (a or b) || (not a) ||
                      (a bitand b) || (a bitor b) || (a xor b) ||
                      (a and_eq b) || (a or_eq b) || (a xor_eq b) || (a not_eq b) ||
                      (compl a);
    (void)ok;
    // a lt b  -> error: expected ')' before 'lt'   (see iso646_lt.cpp)
    // a compl b -> error: expected ')' ... because compl is unary (~): `compl a` only
    return 0;
}
