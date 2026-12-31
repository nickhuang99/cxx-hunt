#include <stack>
#include <cstdio>
int main() {
    std::stack<int> a, b;
    a.push(1); b.push(9);
    a.swap(b);
    printf("%d %d\n", a.top(), b.top());
    return 0;
}
