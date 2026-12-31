#include <deque>
#include <cstdio>
#include <string>
int main() {
    std::deque<int> d;
    d.emplace_back(5);
    std::deque<std::string> s; s.emplace_back(3, 'a');
    printf("%d %d %s\n", d.back(), (int)d.size(), s.back().c_str());
    return 0;
}
