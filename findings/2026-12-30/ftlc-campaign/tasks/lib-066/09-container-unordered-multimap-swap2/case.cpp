#include <unordered_map>
#include <utility>
#include <cstdio>
int main() {
    std::unordered_multimap<int, int> a, b;
    a.insert(std::make_pair(1, 10));
    b.insert(std::make_pair(2, 20));
    b.insert(std::make_pair(2, 21));
    using std::swap;
    swap(a, b);
    std::printf("a=%zu/%d b=%zu/%d\n", a.size(), a.begin()->first, b.size(), b.begin()->first);
    return 0;
}
