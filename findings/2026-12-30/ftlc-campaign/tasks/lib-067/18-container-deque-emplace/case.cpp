#include <deque>
#include <string>
#include <cstdio>
struct P { int a; std::string b; P(int x, const char* s) : a(x), b(s) {} };
int main() {
    std::deque<P> d;
    d.emplace_back(1, "one");
    d.emplace(d.end(), 2, "two");
    std::deque<P>::iterator it = d.emplace(d.begin(), 0, "zero");
    std::printf("sz=%zu ret=%d:%s first=%s\n", d.size(), it->a, it->b.c_str(), d.front().b.c_str());
    return 0;
}
