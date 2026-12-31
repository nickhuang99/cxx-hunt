#include <vector>
#include <deque>
#include <list>
#include <cstdio>
int main() {
    std::vector<int> v{1, 2}, d;
    d.assign(v.begin(), v.end());
    v.insert(v.begin(), 0);
    v.erase(v.begin());
    std::deque<int> q{3};
    std::list<int> l{4};
    std::printf("v=%d d=%d q=%d l=%d\n", v.front(), d.front(), q.front(), l.front());
    return 0;
}
