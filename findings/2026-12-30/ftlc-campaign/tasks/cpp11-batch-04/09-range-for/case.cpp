// 09-range-for — positive penetrating case (N2930/N3271, C++11 [stmt.ranged])
// Exercises: range-for over array and std::vector, const auto& / auto& mutation,
// member begin/end on a user type, ADL free begin/end, temporary container,
// nested range-for, break/continue, and the C++11 semantic (auto&& __range =
// range; begin(__range) != end(__range)).
#include <cstdio>
#include <vector>
#include <initializer_list>

struct Range {
    int data[4];
    int* begin() { return data; }
    int* end() { return data + 4; }
};

namespace ns {
    struct R2 { int v[3]; };
    int* begin(R2& r) { return r.v; }
    int* end(R2& r) { return r.v + 3; }
}

int main() {
    int arr[] = {1, 2, 3, 4};
    int sum = 0;
    for (int x : arr) sum += x;
    std::vector<int> v{10, 20, 30};
    for (int& x : v) x += 1;
    int cs = 0;
    for (const auto& x : v) cs += x;
    Range r{{5, 6, 7, 8}};
    int rs = 0;
    for (int x : r) rs += x;
    ns::R2 r2{{1, 2, 3}};
    int r2s = 0;
    for (int x : r2) r2s += x;
    int tmp = 0;
    for (int x : std::vector<int>{4, 5}) tmp += x;
    int nest = 0;
    for (int a : arr) { for (int b : arr) { if (b > 2) break; nest += a * b; } }
    int odd = 0;
    for (int x : arr) { if (x % 2 == 0) continue; odd += x; }
    std::printf("sum %d v %d %d %d cs %d rs %d r2 %d tmp %d nest %d odd %d\n",
                sum, v[0], v[1], v[2], cs, rs, r2s, tmp, nest, odd);
    return 0;
}
