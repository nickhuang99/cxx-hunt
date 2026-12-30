// deque relational operators (C++17 (1)-(6); (7) <=> is C++20). cppreference deque/operator_cmp.
#include <deque>
#include <cstdio>
int main() {
    std::deque<int> e, d1{1, 2, 3}, d2{1, 2}, d3{1, 2, 3, 4}, d4{2};
    const std::deque<int> cd{1, 2};
    printf("eq=%d ne=%d lt=%d gt=%d le=%d ge=%d cross=%d %d %d %d\n",
           (int)(d1 == d3), (int)(d1 != d2), (int)(d2 < d1), (int)(d1 > d2), (int)(d2 <= d1), (int)(d1 >= d4),
           (int)(e < d1), (int)(d1 < d3), (int)(d3 > d1), (int)(cd == d2));
    return 0;
}
