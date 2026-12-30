#include <queue>
#include <vector>
#include <cstdio>
int main() {
    std::priority_queue<int> a, b;
    a.push(1); a.push(5);
    b.push(9);
    a.swap(b);
    std::printf("a=%zu/%d b=%zu/%d\n", a.size(), a.top(), b.size(), b.top());
    return 0;
}
