#include <unordered_set>
#include <utility>
#include <cstdio>
int main() {
    std::unordered_set<int> a, b;
    a.insert(1);
    b.insert(2); b.insert(3);
    using std::swap;
    swap(a, b);
    std::printf("a=%zu b=%zu has=%d\n", a.size(), b.size(), (int)a.count(2));
    return 0;
}
