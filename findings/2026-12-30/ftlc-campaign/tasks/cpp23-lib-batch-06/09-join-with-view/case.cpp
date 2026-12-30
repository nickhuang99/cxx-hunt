// P2328R1 (join_with_view) / views::join_with — join a range of ranges with a separator
#include <ranges>
#include <vector>
#include <string>
#include <cstdio>

int main() {
    std::vector<std::string> v{"ab", "cd", "ef"};
    std::string out;
    for (char c : v | std::views::join_with('-')) out += c;
    std::printf("[%s] ", out.c_str());
    // vector<vector<int>> joined with single element
    std::vector<std::vector<int>> vv{{1, 2}, {}, {3}};
    int n = 0;
    for (int x : vv | std::views::join_with(0)) ++n;
    std::printf("n=%d ", n);
    // join_with a string pattern
    std::vector<std::string> w{"x", "y"};
    std::string s2;
    for (char c : w | std::views::join_with(std::string("--"))) s2 += c;
    std::printf("s2=%s ", s2.c_str());
    // peek_next / end
    auto j = std::string("abc") | std::views::transform([](char c) { return std::string(1, c); }) | std::views::join_with(',');
    std::string s3;
    for (char c : j) s3 += c;
    std::printf("s3=%s\n", s3.c_str());
    return 0;
}
