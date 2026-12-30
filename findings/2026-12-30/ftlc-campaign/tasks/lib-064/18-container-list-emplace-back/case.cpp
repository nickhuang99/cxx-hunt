#include <list>
#include <string>
#include <cstdio>
struct P { int a; std::string b; P(int x, const char* s) : a(x), b(s) {} };
int main() {
    std::list<P> l;
    l.emplace_back(1, "a");
    l.emplace_back(2, "b");
    std::printf("sz=%zu back=%d:%s\n", l.size(), l.back().a, l.back().b.c_str());
    return 0;
}
