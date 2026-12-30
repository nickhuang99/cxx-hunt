// P0614R1 init-statements for range-based for (ISO C++20 [stmt.ranged])
#include <cstdio>
#include <vector>
struct Scope { int id; ~Scope() { std::printf("dtor %d\n", id); } };
int main() {
    std::vector<int> v{10, 20, 30};
    int sum = 0;
    for (int i = 0; auto x : v) { sum += x + i; ++i; }
    std::printf("sum=%d\n", sum);
    for (auto s = Scope{1}; auto x : v) { std::printf("%d ", x); }
    std::printf("\n");
    for (int i = 0; int x : v) { if (i == 1) continue; std::printf("i=%d x=%d\n", i, x); ++i; }
    return 0;
}
