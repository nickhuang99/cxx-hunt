// feature: prepend_range 泛型（单遍 input range + 非反转顺序保持）
// page: container/list/prepend_range (local: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/list/prepend_range.html)
// why: prepend_range 必须保持 rg 的原顺序（先 rg 首元素在最前），且允许单遍 range。
// case: 单遍 range prepend（顺序确认）+ transform_view 转换 + 空 range 边界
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
    std::list<int> l{9};
    l.prepend_range(OneShot{{1}, {4}});
    std::list<int> got = l;
    std::printf("after_one_shot:");
    for (int x : got) std::printf(" %d", x);
    std::vector<long> ls{0L};
    l.prepend_range(std::views::transform(ls, [](long x){ return int(x); }));
    l.prepend_range(std::views::empty<int>);
    std::printf(" | after_transform:");
    for (int x : l) std::printf(" %d", x);
    std::printf(" n=%zu\n", l.size());
    return 0;
}
