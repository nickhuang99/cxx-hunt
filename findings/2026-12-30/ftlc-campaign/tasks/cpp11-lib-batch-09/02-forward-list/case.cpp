// std::forward_list (C++11, container/forward list) -- singly-linked list
#include <forward_list>
#include <cstdio>
int main() {
    std::forward_list<int> fl = {1, 2, 3};
    fl.push_front(0);
    fl.emplace_after(fl.begin(), 99);
    printf("front=%d second=%d\n", fl.front(), *std::next(fl.begin()));
    fl.insert_after(fl.before_begin(), 5, 7);      // count insert
    fl.pop_front();
    fl.erase_after(fl.before_begin());             // drop first 7
    fl.reverse();
    int n = 0, sum = 0;
    for (int x : fl) { ++n; sum += x; }
    printf("n=%d sum=%d front=%d\n", n, sum, fl.front());
    fl.sort();
    fl.unique();
    printf("sorted=%d,%d,%d,%d\n", *fl.begin(), *std::next(fl.begin()), *std::next(fl.begin(),2), *std::next(fl.begin(),3));
    std::forward_list<int> g = {8, 9};
    fl.merge(g);
    fl.remove(2);
    printf("merged_size=%d g_empty=%d front=%d\n", (int)std::distance(fl.begin(), fl.end()), (int)g.empty(), fl.front());
    fl.clear();
    printf("cleared_empty=%d\n", (int)fl.empty());
    return 0;
}
