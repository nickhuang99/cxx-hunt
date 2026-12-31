#include <list>
#include <string>
#include <cstdio>
int main() {
    std::list<int> l; l.emplace_back(7);
    std::list<std::string> s; s.emplace_back(2, 'b');
    printf("%d %d %s\n", l.back(), (int)l.size(), s.back().c_str());
    return 0;
}
