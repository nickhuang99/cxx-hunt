#include <cstdio>
// P1041R4/P1139R2 stronger Unicode requirements: UCN in identifiers
int \u00E9 = 3;                    // é : valid identifier-start XID_Start
int caf\u00E9() { return \u00E9 + 1; }
int \u0442\u043E\u0432\u0430\u0440 = 5; // Cyrillic identifier
int main() {
    std::printf("%d %d %d\n", caf\u00E9(), \u0442\u043E\u0432\u0430\u0440, \u00E9);
    return 0;
}
