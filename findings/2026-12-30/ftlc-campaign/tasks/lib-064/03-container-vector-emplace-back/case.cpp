#include <vector>
#include <string>
#include <cstdio>
struct S { std::string s; S(int n, char c) : s((size_t)n, c) {} };
int main() {
    std::vector<S> v;
    for (int i = 0; i < 5; ++i) v.emplace_back(i, (char)('a' + i));
    v.emplace_back(3, 'z');
    std::printf("sz=%zu last=%s mid=%zu\n", v.size(), v.back().s.c_str(), v[3].s.size());
    return 0;
}
