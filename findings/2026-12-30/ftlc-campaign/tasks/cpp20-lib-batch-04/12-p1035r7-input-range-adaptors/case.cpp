// P1035R7 Input range adaptors — std::views::istream<T>, std::ranges::basic_istream_view
// cppreference: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/istream_view.html
// Why: read formatted values lazily from an istream inside a range pipeline.
#include <ranges>
#include <sstream>
#include <string>
#include <vector>
#include <cstdio>

int main() {
    std::istringstream in("10 20 30 40 50");
    std::vector<int> v;
    for (int x : std::views::istream<int>(in) | std::views::take(3)) v.push_back(x);
    printf("take=%zu %d %d %d\n", v.size(), v[0], v[1], v[2]);
    int rest = 0;
    while (in >> rest) { printf("rest=%d\n", rest); }

    std::istringstream ws("alpha beta gamma");
    std::vector<std::string> words;
    for (auto&& w : std::views::istream<std::string>(ws)) words.push_back(w);
    printf("words=%zu %s %s %s\n", words.size(), words[0].c_str(), words[1].c_str(), words[2].c_str());

    std::istringstream nums("1 2 3 4");
    std::ranges::basic_istream_view<int, char> iv(nums);
    printf("first=%d\n", *iv.begin());

    std::istringstream empty("");
    int cnt = 0;
    for (int x : std::views::istream<int>(empty)) { (void)x; ++cnt; }
    printf("empty_cnt=%d\n", cnt);
    return 0;
}
