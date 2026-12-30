#include <cstdio>
// P2558R2: '@', '$', '`' are in the basic character set (usable in literals; '$' also in identifiers).
int dollar$id = 7;
int main() {
    char at = '@', dol = '$', grave = '`';
    printf("%d %d %d %d\n", (int)at, (int)dol, (int)grave, dollar$id);
    return (at == 64 && dol == 36 && grave == 96 && dollar$id == 7) ? 0 : 1;
}
