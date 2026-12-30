// C++23 P1206R7 unordered_map::insert_range(R&&) — since C++23, must be absent under -std=c++17
#include <unordered_map>
#include <vector>
#include <utility>
#include <cstdio>
int main() {
    std::unordered_map<int, int> m{{1, 1}};
    std::vector<std::pair<int, int>> v{{1, 9}, {2, 2}};
    m.insert_range(v);
    std::printf("sz=%zu\n", m.size());
    return 0;
}
