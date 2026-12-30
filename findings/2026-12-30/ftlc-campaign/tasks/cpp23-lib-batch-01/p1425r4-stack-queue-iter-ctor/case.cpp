// P1425R4 Iterator pair constructors for std::stack and std::queue
#include <stack>
#include <queue>
#include <vector>
#include <list>
#include <deque>
#include <cstdio>
int main() {
    std::vector<int> v{1, 2, 3, 4};
    std::stack<int, std::vector<int>> s(v.begin(), v.end());
    std::queue<int> q(v.begin(), v.end());
    std::deque<int> dq{9, 8};
    std::stack<int> sd(dq.begin(), dq.end());
    std::printf("%d %d %d\n", (int)s.size(), s.top(), (int)q.size());
    std::printf("%d %d %d\n", q.front(), q.back(), sd.top());
    std::list<int> l{5, 6};
    std::queue<int, std::list<int>> ql(l.begin(), l.end());
    std::printf("%d %d %d\n", ql.front(), ql.back(), (int)ql.size());
}
