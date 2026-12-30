#include <deque>
#include <cstdio>
int main() {
    std::deque<int> d;
    d.push_back(1); d.push_back(2); d.push_back(3);
    int s = 0;
    for (std::deque<int>::reverse_iterator it = d.rbegin(); it != d.rend(); ++it) s = s * 10 + *it;
    std::printf("s=%d\n", s);
    return 0;
}
