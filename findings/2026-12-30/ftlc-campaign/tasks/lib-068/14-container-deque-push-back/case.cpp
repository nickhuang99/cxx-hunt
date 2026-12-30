#include <deque>
#include <cstdio>
int main() {
    std::deque<int> d;
    d.push_back(1);
    d.push_back(2);
    std::printf("sz=%zu back=%d\n", d.size(), d.back());
    return 0;
}
