#include <deque>
#include <string>
#include <cstdio>
struct P { int a; std::string b; P(int x, const char* s) : a(x), b(s) {} };
int main() {
    std::deque<P> d;
    d.emplace_front(1, "a");
    d.emplace_front(2, "b");
    std::printf("sz=%zu f=%d:%s\n", d.size(), d.front().a, d.front().b.c_str());
    return 0;
}
