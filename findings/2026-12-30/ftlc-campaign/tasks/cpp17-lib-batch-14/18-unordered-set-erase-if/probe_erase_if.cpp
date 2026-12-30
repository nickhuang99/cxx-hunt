// C++20 P0458R2 std::erase_if(unordered_set&, Pred) — since C++20, must be absent under -std=c++17
#include <unordered_set>
#include <cstdio>
int main() {
    std::unordered_set<int> s{1, 2, 3};
    auto n = std::erase_if(s, [](int x) { return x % 2 == 1; });
    std::printf("n=%d sz=%zu\n", (int)n, s.size());
    return 0;
}
