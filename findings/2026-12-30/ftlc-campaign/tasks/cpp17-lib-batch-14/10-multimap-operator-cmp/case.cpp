// multimap relational operators (C++17: (1)-(6) ==,!=,<,<=,>,>=; (7) <=> is C++20). cppreference multimap/operator_cmp.
#include <map>
#include <string>
#include <cstdio>
int main() {
    std::multimap<int, std::string> a{{1, "x"}, {1, "y"}, {2, "z"}}, b{{1, "x"}, {1, "y"}}, c = a;
    printf("eq=%d %d ne=%d %d lt=%d gt=%d le=%d ge=%d\n",
           (int)(a == c), (int)(a == b), (int)(a != c), (int)(a != b),
           (int)(a < b), (int)(a > b), (int)(a <= c), (int)(a >= c));
    // comparison ignores Compare ordering: lexicographic over element sequence
    std::multimap<int, int, std::greater<int>> g1{{1, 1}, {2, 2}}, g2{{2, 2}, {1, 1}};
    printf("g=%d %d %d\n", (int)(g1 == g2), (int)(g1 < g2), (int)(g1 > g2));
    return 0;
}
