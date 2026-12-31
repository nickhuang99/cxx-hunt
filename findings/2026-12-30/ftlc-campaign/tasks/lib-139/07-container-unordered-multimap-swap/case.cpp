#include <unordered_map>
#include <cstdio>
int main() {
    std::unordered_multimap<int, int> a{{1, 1}, {2, 2}}, b{{3, 3}};
    a.swap(b);
    std::printf("a=%d b=%d\n", (int)a.size(), (int)b.size());
    return 0;
}
