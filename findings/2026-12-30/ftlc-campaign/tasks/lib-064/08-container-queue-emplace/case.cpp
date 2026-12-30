#include <queue>
#include <string>
#include <cstdio>
struct T { int a; std::string b; T(int x, const char* s) : a(x), b(s) {} };
int main() {
    std::queue<T> q;
    q.emplace(1, "one");
    q.emplace(2, "two");
    std::printf("sz=%zu f=%d:%s b=%d:%s\n", q.size(), q.front().a, q.front().b.c_str(),
                q.back().a, q.back().b.c_str());
    return 0;
}
