// P1206R7: ranges::to, from_range_t tagged constructors, append_range/insert_range/assign_range
#include <ranges>
#include <vector>
#include <string>
#include <list>
#include <map>
#include <cstdio>
#include <utility>

int main() {
    auto v = std::views::iota(1, 5) | std::ranges::to<std::vector<int>>();
    auto l = v | std::ranges::to<std::list>();
    auto s = std::views::iota('a', 'e') | std::ranges::to<std::string>();
    std::vector<int> src{1, 2, 3, 4};
    auto m = src | std::views::transform([](int x) { return std::pair<int, int>{x, x * x}; })
             | std::ranges::to<std::map<int, int>>();
    std::vector<int> w(std::from_range, src);
    std::vector<int> dst;
    dst.append_range(src);
    std::list<int> li;
    li.insert_range(li.end(), src);
    std::vector<int> asg;
    asg.assign_range(src);
    std::printf("v=%zu l=%zu s=%s m=%zu w=%zu dst=%zu li=%zu asg=%zu last=%d\n",
                v.size(), l.size(), s.c_str(), m.size(), w.size(), dst.size(), li.size(), asg.size(), m[4]);
    return 0;
}
