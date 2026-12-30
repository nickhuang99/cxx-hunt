// P2441R2: views::join_with
#include <ranges>
#include <vector>
#include <string>
#include <cstdio>

int main() {
    std::vector<std::string> words{"hello", "world", "x"};
    std::string out;
    for (char c : words | std::views::join_with(std::string_view(" "))) out += c;
    std::vector<std::vector<int>> vv{{1, 2}, {3}, {}};
    int arr[10]; int n = 0;
    for (int x : vv | std::views::join_with(std::views::single(0))) { if (n < 10) arr[n++] = x; }
    char digits[32]; int dn = 0;
    for (int i = 0; i < n; ++i) digits[dn++] = char('0' + arr[i]);
    digits[dn] = 0;
    std::string out3;
    std::vector<std::string> w2{"a", "b"};
    for (char c : w2 | std::views::join_with('-')) out3 += c;
    std::printf("out=[%s] n=%d [%s] c=[%s]\n", out.c_str(), n, digits, out3.c_str());
    return 0;
}
