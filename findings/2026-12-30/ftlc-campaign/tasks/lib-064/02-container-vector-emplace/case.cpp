#include <vector>
#include <string>
#include <cstdio>
struct P { int a; std::string s; P(int x, const char* t) : a(x), s(t) {} };
int main() {
    std::vector<P> v;
    v.reserve(4);
    v.emplace_back(1, "one");
    std::vector<P>::iterator it = v.emplace(v.begin(), 0, "zero");
    int ra = it->a;
    v.emplace(v.end(), 2, "two");
    std::printf("sz=%zu first=%d:%s retA=%d last=%d:%s\n", v.size(), v[0].a, v[0].s.c_str(),
                ra, v[2].a, v[2].s.c_str());
    return 0;
}
