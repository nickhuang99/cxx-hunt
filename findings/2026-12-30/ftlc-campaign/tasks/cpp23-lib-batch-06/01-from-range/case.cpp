// P1206R7: std::from_range / std::from_range_t (containers range-constructor tag)
#include <ranges>
#include <vector>
#include <string>
#include <cstdio>
int main() {
    std::vector<int> src{1, 2, 3, 4};
    std::vector<int> v(std::from_range, src);
    std::vector<int> v2(std::from_range, src | std::views::filter([](int x) { return x % 2 == 0; }));
    std::vector<int> v3(std::from_range_t{}, src | std::views::transform([](int x) { return x * 10; }));
    std::string s(std::from_range, std::vector<char>{'a', 'b', 'c'});
    std::vector<int> e(std::from_range, std::vector<int>{});
    std::printf("%zu %zu %zu %s %d ", v.size(), v2.size(), v3.size(), s.c_str(), (int)e.empty());
    std::printf("%d %d %d\n", v[0], v2[1], v3[2]);
    return 0;
}
