#include <stack>
#include <utility>
#include <cstdio>
int main() {
    std::stack<int> a, b;
    a.push(1);
    b.push(2); b.push(3);
    using std::swap;
    swap(a, b);
    std::printf("a=%zu/%d b=%zu/%d\n", a.size(), a.top(), b.size(), b.top());
    return 0;
}
