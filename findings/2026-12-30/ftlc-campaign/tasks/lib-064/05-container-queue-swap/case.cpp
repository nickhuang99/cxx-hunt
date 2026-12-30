#include <queue>
#include <deque>
#include <cstdio>
int main() {
    std::queue<int> a, b;
    a.push(1); a.push(2);
    b.push(9);
    a.swap(b);
    std::printf("a=%zu/%d b=%zu/%d\n", a.size(), a.front(), b.size(), b.front());
    return 0;
}
