#include <stack>
#include <cstdio>
int main() {
    std::stack<int> s;
    s.push(1); s.push(2); s.push(3);
    s.pop();
    std::printf("top=%d sz=%zu\n", s.top(), s.size());
    return 0;
}
