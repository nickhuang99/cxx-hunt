// P2442R1: views::chunk and views::slide
#include <ranges>
#include <vector>
#include <cstdio>

int main() {
    std::vector<int> v{1, 2, 3, 4, 5, 6, 7};
    std::string a, b;
    for (auto c : v | std::views::chunk(3)) {
        for (int x : c) a += char('0' + x);
        a += '|';
    }
    for (auto s : v | std::views::slide(3)) {
        for (int x : s) b += char('0' + x);
        b += '|';
    }
    std::string big, wide;
    for (auto c : v | std::views::chunk(10)) big += char('0' + (int)c.size());
    for (auto s : v | std::views::slide(10)) wide += 'x';
    std::printf("chunk=[%s] slide=[%s] big=[%s] wide=[%s]\n",
                a.c_str(), b.c_str(), big.c_str(), wide.c_str());
    return 0;
}
