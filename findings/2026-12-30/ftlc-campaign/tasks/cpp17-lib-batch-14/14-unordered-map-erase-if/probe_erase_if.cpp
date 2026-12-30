// C++20 P0458R2 std::erase_if(unordered_map&, Pred) — since C++20, must be absent under -std=c++17
#include <unordered_map>
#include <cstdio>
int main() {
    std::unordered_map<int, int> m{{1, 1}, {2, 2}, {3, 3}};
    auto n = std::erase_if(m, [](const std::pair<const int, int>& p) { return p.first % 2 == 1; });
    std::printf("n=%d sz=%zu\n", (int)n, m.size());
    return 0;
}
