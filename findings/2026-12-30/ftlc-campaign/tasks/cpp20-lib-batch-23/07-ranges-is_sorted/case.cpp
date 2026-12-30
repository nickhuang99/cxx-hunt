#include <algorithm>
#include <cstdio>
#include <functional>
#include <vector>

struct S { int k; };

int main() {
    std::vector<int> a{1, 2, 3, 4};
    std::vector<int> b{1, 2, 4, 3};
    std::printf("a=%d b=%d\n", std::ranges::is_sorted(a) ? 1 : 0,
                std::ranges::is_sorted(b) ? 1 : 0);
    std::vector<int> c{4, 3, 2, 1};
    std::printf("desc=%d\n", std::ranges::is_sorted(c, std::greater<>{}) ? 1 : 0);
    std::vector<S> s{{1}, {2}, {2}};
    std::printf("proj=%d\n", std::ranges::is_sorted(s, std::less<>{}, &S::k) ? 1 : 0);
    std::vector<S> s2{{2}, {1}};
    std::printf("proj2=%d\n", std::ranges::is_sorted(s2, std::less<>{}, &S::k) ? 1 : 0);
    std::vector<int> e;
    std::printf("empty=%d single=%d\n", std::ranges::is_sorted(e) ? 1 : 0,
                std::ranges::is_sorted(std::vector<int>{5}) ? 1 : 0);
    std::vector<int> dup{2, 2, 2};
    std::printf("dup=%d\n", std::ranges::is_sorted(dup) ? 1 : 0);
}
