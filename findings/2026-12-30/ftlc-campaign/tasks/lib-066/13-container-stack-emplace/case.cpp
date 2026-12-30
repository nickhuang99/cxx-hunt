#include <stack>
#include <string>
#include <cstdio>
struct T { int a; std::string b; T(int x, const char* s) : a(x), b(s) {} };
int main() {
    std::stack<T> s;
    s.emplace(1, "a");
    s.emplace(2, "b");
    std::printf("sz=%zu top=%d:%s\n", s.size(), s.top().a, s.top().b.c_str());
    return 0;
}
