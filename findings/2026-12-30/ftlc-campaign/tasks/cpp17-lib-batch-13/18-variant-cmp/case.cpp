// operator==, !=, <, <=, >, >= for variant (C++17): index first, then alternative value
#include <variant>
#include <cstdio>
#include <string>
int main() {
    std::variant<int, std::string> a = 1, b = 2, c = 1, s = std::string("0");
    printf("eq=%d neq=%d lt=%d gt=%d le=%d ge=%d\n",
           (int)(a == c), (int)(a != b), (int)(a < b), (int)(b > a), (int)(a <= c), (int)(a >= c));
    printf("idx_lt=%d idx_gt=%d\n", (int)(a < s), (int)(s > a));
    std::variant<int, double> d = 1, e = 1.0;
    printf("cross_idx=%d\n", (int)(d < e));
    return 0;
}
