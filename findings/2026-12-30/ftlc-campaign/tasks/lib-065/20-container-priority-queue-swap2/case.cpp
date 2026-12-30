#include <queue>
#include <utility>
#include <cstdio>
int main() {
    std::priority_queue<int> a, b;
    a.push(4);
    b.push(2); b.push(8);
    using std::swap;
    swap(a, b);
    std::printf("a=%zu/%d b=%zu/%d\n", a.size(), a.top(), b.size(), b.top());
    return 0;
}
