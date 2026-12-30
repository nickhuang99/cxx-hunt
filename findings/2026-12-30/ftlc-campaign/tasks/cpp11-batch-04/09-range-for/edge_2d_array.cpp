// 09-range-for — EDGE: an array range-for copies by value when written `int x`;
// range-for over a temporary std::initializer_list; modifying container during
// iteration is UB — not tested; instead test const array and 2D array.
#include <cstdio>
#include <initializer_list>
int main() {
    int a[2][3] = {{1, 2, 3}, {4, 5, 6}};
    int s = 0;
    for (auto& row : a) for (int x : row) s += x;
    for (int x : {7, 8, 9}) s += x;
    const int ca[2] = {10, 20};
    int cs = 0;
    for (int x : ca) cs += x;
    std::printf("s %d cs %d\n", s, cs);
    return 0;
}
