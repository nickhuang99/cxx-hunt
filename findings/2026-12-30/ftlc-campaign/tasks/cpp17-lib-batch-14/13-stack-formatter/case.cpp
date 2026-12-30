// std::formatter<std::stack> (C++23, P2286R8). cppreference stack/formatter: "(since C++23)".
// Under -std=c++17 neither <format> nor the specialization exists; probe_format_tu tests the <format> leak separately.
#include <stack>
#include <vector>
#include <cstdio>
int main() {
    std::stack<int, std::vector<int>> s;
    s.push(1); s.push(2);
    printf("top=%d sz=%zu\n", s.top(), s.size());
    return 0;
}
