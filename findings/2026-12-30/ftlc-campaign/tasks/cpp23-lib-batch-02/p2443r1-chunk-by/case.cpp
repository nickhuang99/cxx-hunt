// P2443R1: views::chunk_by
#include <ranges>
#include <vector>
#include <functional>
#include <cstdio>
#include <string>

int main() {
    std::vector<int> v{1, 1, 2, 2, 2, 3, 1};
    std::string a;
    for (auto c : v | std::views::chunk_by(std::equal_to{})) {
        a += char('0' + (int)c.size());
        a += ':';
        a += char('0' + *c.begin());
        a += ' ';
    }
    std::vector<int> e;
    int n = 0;
    for (auto c : e | std::views::chunk_by(std::equal_to{})) { (void)c; ++n; }
    std::vector<int> one{7};
    int m = 0;
    for (auto c : one | std::views::chunk_by(std::equal_to{})) { m += (int)c.size(); }
    std::printf("a=[%s] empty_groups=%d one=%d\n", a.c_str(), n, m);
    return 0;
}
