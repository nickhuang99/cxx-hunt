#include <list>
#include <string>
#include <cstdio>
struct P { int a; std::string b; P(int x, const char* s) : a(x), b(s) {} };
int main() {
    std::list<P> l;
    l.emplace_back(1, "one");
    std::list<P>::iterator keep = l.begin();
    std::list<P>::iterator it = l.emplace(keep, 0, "zero");
    l.emplace(l.end(), 2, "two");
    std::printf("ret=%d:%s keep=%d:%s sz=%zu\n", it->a, it->b.c_str(), keep->a, keep->b.c_str(), l.size());
    return 0;
}
