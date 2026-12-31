#include <stack>
#include <cstdio>
int main() {
    std::stack<int> s;
    s.emplace(4); s.emplace(5);
    printf("%d %d\n", s.top(), (int)s.size());
    return 0;
}
