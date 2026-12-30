#include <deque>
#include <string>
#include <cstdio>
struct P { int a; std::string b; P(int x, const char* s) : a(x), b(s) {} };
int main() {
    std::deque<P> d;
    d.emplace_back(1, "a");
    d.emplace_back(2, "b");
    std::printf("sz=%zu b=%d:%s\n", d.size(), d.back().a, d.back().b.c_str());
    return 0;
}
