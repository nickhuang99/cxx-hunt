// std::unordered_map::insert_range (C++23, P1206R7). cppreference unordered_map/insert_range: "(since C++23)".
// Under -std=c++17 the member must not exist; case.cpp is the C++17 legal subset (insert(It,It) / emplace).
#include <unordered_map>
#include <vector>
#include <utility>
#include <cstdio>
int main() {
    std::unordered_map<int, int> m{{1, 1}};
    std::vector<std::pair<int, int>> v{{1, 9}, {2, 2}, {3, 3}};
    m.insert(v.begin(), v.end());                      // C++17 iterator-range insert (no overwrite of existing key)
    printf("sz=%zu m1=%d m2=%d\n", m.size(), m.at(1), m.at(2));
    return 0;
}
