#include <cstdio>
#include <cstring>
// P1009R2 (DR11) array size deduction in new-expressions
int main() {
    int* a = new int[]{1, 2, 3};
    char* c = new char[]{"hi"};
    struct S { int x, y; };
    S* s = new S[]{{1, 2}, {3, 4}};
    int* e = new int[]{};
    auto* p = new int[2]{7, 8};
    std::printf("%d %d %d %d %d %d\n", a[2], (int)std::strlen(c), c[1], s[1].x, s[1].y, e == nullptr ? -1 : 0);
    std::printf("%d %d\n", p[0], p[1]);
    delete[] a; delete[] c; delete[] s; delete[] e; delete[] p;
    return 0;
}
