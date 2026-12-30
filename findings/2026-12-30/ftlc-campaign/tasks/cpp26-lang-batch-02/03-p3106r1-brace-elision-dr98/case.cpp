// P3106R1 / CWG 2149 (DR98): brace elision applies during array size deduction
#include <cstdio>
struct Y { int i, j, k; };
Y y[] = { 1, 2, 3, 4, 5, 6 };
int yy[][2] = { 1, 2, 3, 4 };
struct A { int x, y; };
struct B { int a; A b[]; };
B bb = { 1, 2, 3, 4, 5 };
A a2[][2] = { {1,2}, 3,4, 5,6, 7,8 };
char s[][4] = { "ab", "cd" };
int main() {
    std::printf("%zu %d %d %zu %d %zu %s %s %d %d\n",
        sizeof(y)/sizeof(Y), y[1].i, y[1].k, sizeof(yy)/sizeof(yy[0]), yy[1][1],
        sizeof(s)/sizeof(s[0]), s[0], s[1], bb.b[1].x, a2[1][1].y);
    return 0;
}
