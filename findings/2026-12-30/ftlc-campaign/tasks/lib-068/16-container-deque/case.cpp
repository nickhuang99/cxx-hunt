#include <deque>
#include <stdexcept>
#include <cstdio>
int main() {
    std::deque<int> d;
    d.push_back(2); d.push_front(1); d.push_back(3);
    d.insert(d.begin() + 1, 9);
    int oor = 0;
    try { d.at(100); } catch (const std::out_of_range&) { oor = 1; }
    std::printf("sz=%zu a0=%d a1=%d back=%d oor=%d\n", d.size(), d[0], d[1], d.back(), oor);
    return 0;
}
