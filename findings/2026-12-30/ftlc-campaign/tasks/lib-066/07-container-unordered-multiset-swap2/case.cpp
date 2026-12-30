#include <unordered_set>
#include <utility>
#include <cstdio>
int main() {
    std::unordered_multiset<int> a, b;
    a.insert(1); a.insert(1);
    b.insert(2);
    using std::swap;
    swap(a, b);
    std::printf("a=%zu/%d b=%zu/%d\n", a.size(), *a.begin(), b.size(), *b.begin());
    return 0;
}
