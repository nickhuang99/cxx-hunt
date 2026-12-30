#include <deque>
#include <cstdio>
int main() {
    std::deque<int> d;
    d.push_back(1); d.push_back(2); d.push_back(3);
    std::deque<int>::reverse_iterator r = d.rbegin();
    int a = *r;
    ++r;
    int b = *r;
    const std::deque<int>& cd = d;
    std::printf("a=%d b=%d cr=%d\n", a, b, *cd.crbegin());
    return 0;
}
