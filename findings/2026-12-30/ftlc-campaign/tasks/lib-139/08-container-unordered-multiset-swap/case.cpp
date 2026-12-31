#include <unordered_set>
#include <cstdio>
int main() {
    std::unordered_multiset<int> a{1, 1, 2}, b{5};
    a.swap(b);
    std::printf("a=%d b=%d cnt5=%d\n", (int)a.size(), (int)b.size(), (int)a.count(5));
    return 0;
}
