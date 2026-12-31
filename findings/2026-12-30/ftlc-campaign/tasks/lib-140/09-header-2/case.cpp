#include <array>
#include <deque>
#include <list>
#include <forward_list>
#include <queue>
#include <stack>
#include <cstdio>
int main() {
    std::array<int, 2> a{1, 2};
    std::deque<int> d{3};
    std::list<int> l{4};
    std::forward_list<int> fl{5};
    std::queue<int> q; q.push(6);
    std::stack<int> s; s.push(7);
    std::printf("%d %d %d %d %d %d\n", a[1], d[0], l.front(), fl.front(), q.front(), s.top());
    return 0;
}
