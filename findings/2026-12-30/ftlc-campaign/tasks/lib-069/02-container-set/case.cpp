#include <set>
#include <cstdio>
int main() {
    std::set<int> s;
    s.insert(3); s.insert(1); s.insert(2); s.insert(2);
    std::set<int>::iterator it = s.lower_bound(2);
    std::pair<std::set<int>::iterator, std::set<int>::iterator> r = s.equal_range(2);
    std::size_t n = s.erase(3);
    std::printf("sz=%zu lb=%d eq=%ld erased=%zu first=%d\n", s.size(), *it, (long)std::distance(r.first, r.second), n, *s.begin());
    return 0;
}
