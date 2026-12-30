#include <deque>
#include <cstdio>
int main() {
    std::deque<int> d;
    bool e = d.begin() == d.end();
    d.push_back(1); d.push_back(2);
    const std::deque<int>& cd = d;
    std::printf("empty=%d eq=%d\n", (int)e, (int)(d.end() == cd.cend()));
    return 0;
}
