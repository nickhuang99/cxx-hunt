#include <vector>
#include <string>
#include <cstdio>
struct P { int a; int b; P(int x, int y) : a(x), b(y) {} };
int main() {
    std::vector<P> v;
    v.emplace_back(1, 2);
    std::printf("n=%zu a=%d b=%d\n", v.size(), v[0].a, v[0].b);
    return 0;
}
