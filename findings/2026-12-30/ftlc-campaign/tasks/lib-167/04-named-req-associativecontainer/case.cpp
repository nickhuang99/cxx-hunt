#include <set>
#include <cstdio>
struct Less { bool operator()(int a, int b) const { return a > b; } };
int main() {
    std::set<int, Less> s;
    s.insert(1); s.insert(3); s.insert(2);
    std::set<int, Less>::iterator it = s.lower_bound(2);
    std::printf("size=%zu kb=%d first=%d lb=%d\n", s.size(), (int)s.key_comp()(3, 2),
                *s.begin(), *it);
    return 0;
}
