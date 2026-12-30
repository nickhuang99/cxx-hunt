// feature: append_range（container-compatible-range 泛参：input_range，一次性消费，元素可转换）
// page: container/vector/append_range (local: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/vector/append_range.html)
// why: 约束是 container-compatible-range<T>（input_range 且 convertible_to<T>），
//      不是 pair<iterator>：单遍 range（istream 风格 / transform_view）也能用。
// case: ① transform_view（元素类型不同，需转换 int←long）② 单遍自写 input iterator range
//       ③ 空 range 边界 ④ 追加后 size 与内容
#include <vector>
#include <ranges>
#include <cstdio>
#include <iterator>

struct OneShotRange {           // 单遍 input range：只能解引用一次 + 前进一步
    struct It {
        using value_type = int; using difference_type = std::ptrdiff_t;
        using iterator_concept = std::input_iterator_tag;
        int n;
        int operator*() const { return n; }
        It& operator++() { ++n; return *this; }
        void operator++(int) { ++n; }
        bool operator==(const It& o) const { return n == o.n; }
    };
    It b_, e_;
    It begin() const { return b_; }
    It end() const { return e_; }
};

int main() {
    std::vector<int> v{1};
    std::vector<long> longs{10L, 20L};
    v.append_range(std::views::transform(longs, [](long x) { return int(x + 1); }));
    v.append_range(OneShotRange{{7}, {10}});
    v.append_range(std::views::empty<int>);
    std::printf("n=%zu:", v.size());
    for (int x : v) std::printf(" %d", x);
    std::printf("\n");
    return 0;
}
