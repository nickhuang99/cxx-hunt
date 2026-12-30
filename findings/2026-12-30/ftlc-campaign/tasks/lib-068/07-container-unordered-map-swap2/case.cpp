#include <unordered_map>
#include <utility>
#include <cstdio>
int main() {
    std::unordered_map<int, int> a, b;
    a[1] = 10;
    b[2] = 20; b[3] = 30;
    using std::swap;
    swap(a, b);
    std::printf("a=%zu b=%zu v=%d\n", a.size(), b.size(), a[2]);
    return 0;
}
