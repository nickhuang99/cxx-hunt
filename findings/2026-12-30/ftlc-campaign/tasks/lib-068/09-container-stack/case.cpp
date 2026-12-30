#include <stack>
#include <deque>
#include <cstdio>
int main() {
    std::stack<int, std::deque<int> > s(std::deque<int>(2, 7));
    s.push(8);
    s.pop();
    std::stack<int> t;
    t.push(7); t.push(7);
    std::printf("sz=%zu top=%d eq=%d empty=%d\n", s.size(), s.top(), (int)(s == t), (int)s.empty());
    return 0;
}
