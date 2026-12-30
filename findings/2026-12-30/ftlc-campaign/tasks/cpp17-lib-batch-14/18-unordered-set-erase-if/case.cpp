// std::erase_if(std::unordered_set) (C++20, P0458R2). cppreference unordered_set/erase_if: "(since C++20)".
#include <unordered_set>
#include <cstdio>
int main() {
    std::unordered_set<int> s{1, 2, 3, 4};
    for (auto it = s.begin(); it != s.end();) it = (*it % 2 == 0) ? s.erase(it) : std::next(it);
    printf("sz=%zu has1=%d has2=%d\n", s.size(), (int)s.count(1), (int)s.count(2));
    return 0;
}
