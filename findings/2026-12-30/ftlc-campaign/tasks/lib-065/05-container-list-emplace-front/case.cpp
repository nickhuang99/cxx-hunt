#include <list>
#include <string>
#include <cstdio>
struct P { int a; std::string b; P(int x, const char* s) : a(x), b(s) {} };
int main() {
    std::list<P> l;
    l.emplace_front(1, "a");
    l.emplace_front(2, "b");
    std::printf("sz=%zu first=%d:%s\n", l.size(), l.front().a, l.front().b.c_str());
    return 0;
}
