#include <vector>
#include <deque>
#include <list>
#include <cstdio>
int main() {
    std::vector<int> v; v.push_back(1);
    std::deque<int> d; d.push_back(2);
    std::list<int> l; l.push_back(3);
    printf("%d %d %d\n", v.front(), d.front(), l.front());
    return 0;
}
