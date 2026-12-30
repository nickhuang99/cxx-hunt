#include <deque>
#include <type_traits>
#include <cstdio>
int main() {
    std::deque<int> d;
    d.push_back(1); d.push_back(2);
    d.push_front(0);
    const std::deque<int>& cd = d;
    std::deque<int>::const_iterator cb = cd.begin();
    bool same = std::is_same<decltype(cd.begin()), std::deque<int>::const_iterator>::value;
    int n = 0;
    for (std::deque<int>::iterator it = d.begin(); it != d.end(); ++it) ++n;
    *d.begin() = 5;
    std::printf("n=%d first=%d cfirst=%d same=%d\n", n, d.front(), *cb, (int)same);
    return 0;
}
