// P2321R2: views::zip_transform / zip_transform_view
#include <ranges>
#include <vector>
#include <string>
#include <cstdio>

int main() {
    std::vector<int> a{1, 2, 3, 4};
    std::vector<char> b{'w', 'x', 'y', 'z'};
    auto zt = std::views::zip_transform([](int x, char y) { return x * 10 + (y - 'a'); }, a, b);
    static_assert(std::ranges::sized_range<decltype(zt)>);
    std::printf("%zu: ", zt.size());
    for (int x : zt) std::printf("%d ", x);
    std::printf("| ");
    // 3 ranges, shortest-length rule
    std::vector<int> c{1, 1};
    auto zt3 = std::views::zip_transform([](char y, int x, int z) { return int(y) + x + z; }, b, a, c);
    for (int x : zt3) std::printf("%d ", x);
    std::printf("| ");
    // single range transform form
    auto t1 = std::views::zip_transform([](int x) { return x * x; }, a);
    for (int x : t1) std::printf("%d ", x);
    std::printf("| ");
    // rvalue references: sort-with-different-keys style
    std::vector<std::string> words{"bb", "a", "ccc"};
    std::vector<int> keys{2, 1, 3};
    auto zipped = std::views::zip_transform([](const std::string& s, int k) { return int(s.size()) * 10 + k; }, words, keys);
    int sum = 0;
    for (int v : zipped) sum += v;
    std::printf("sum=%d\n", sum);
    return 0;
}
