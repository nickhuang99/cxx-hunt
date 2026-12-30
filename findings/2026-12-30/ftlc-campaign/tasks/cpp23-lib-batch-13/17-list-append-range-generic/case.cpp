// feature: append_range 泛型（单遍 input range + 元素类型转换）
// page: container/list/append_range (local: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/list/append_range.html)
// why: container-compatible-range 允许 input_range 与可转换元素类型。
// case: 单遍 range 追加 + transform_view 转换追加 + 空 range
#include <list>
#include <ranges>
#include <vector>
#include <cstdio>

struct OneShot {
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
    std::list<int> l{1};
    l.append_range(OneShot{{2}, {4}});
    std::vector<long> ls{5L, 6L};
    l.append_range(std::views::transform(ls, [](long x){ return int(x * 2); }));
    l.append_range(std::views::empty<int>);
    std::printf("n=%zu:", l.size());
    for (int x : l) std::printf(" %d", x);
    std::printf("\n");
    return 0;
}
