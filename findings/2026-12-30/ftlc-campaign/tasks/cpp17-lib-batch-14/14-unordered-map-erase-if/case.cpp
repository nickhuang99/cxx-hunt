// std::erase_if(std::unordered_map) (C++20, P0458R2). cppreference unordered_map/erase_if: "(since C++20)".
// Under -std=c++17 the function template must not exist; probe_erase_if tests it.
#include <unordered_map>
#include <cstdio>
int main() {
    std::unordered_map<int, int> m{{1, 10}, {2, 20}, {3, 30}};
    // C++17 equivalent of erase_if written by hand (erase(iterator) returns the next iterator since C++11)
    for (auto it = m.begin(); it != m.end();) it = (it->first % 2 == 1) ? m.erase(it) : std::next(it);
    printf("sz=%zu has2=%d\n", m.size(), (int)m.count(2));
    return 0;
}
