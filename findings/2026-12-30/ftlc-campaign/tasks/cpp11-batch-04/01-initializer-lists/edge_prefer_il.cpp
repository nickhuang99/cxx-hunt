// 01-initializer-lists — EDGE: empty braces value-initialize;
// initializer_list ctor is preferred over other ctors; nested braces.
#include <cstdio>
#include <vector>
struct C {
    int which;
    C(int, int) : which(1) {}
    C(std::initializer_list<int>) : which(2) {}
};
int main() {
    int z{};             // value-init -> 0
    int* p{};            // null pointer
    C c2{1, 2};          // initializer_list preferred ([over.match.list])
    C c3(1, 2);          // paren -> (int,int)
    std::vector<std::vector<int> > vv{{1, 2}, {3}};
    std::printf("z %d null %d which %d %d vv %d %d %d\n", z, (int)(p == 0), c2.which, c3.which,
                (int)vv.size(), vv[0][1], vv[1][0]);
    return 0;
}
