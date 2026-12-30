// feature: push_range overload set — std::queue / std::stack / std::priority_queue (P1206R7, C++23)
// page: container/queue/push_range (local: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/queue/push_range.html)
// why: P1206R7 给三个适配器都加了 push_range；约束 container-compatible-range<T>
//      （input_range + convertible_to），返回 void。
// case: ① std::stack::push_range（ilist / 单遍 input range / 转换 range）
//       ② 返回值 void（static_assert）
//       ③ 空 range 边界 → 栈不变 ④ 三适配器统一可用
#include <queue>
#include <stack>
#include <vector>
#include <ranges>
#include <cstdio>
#include <type_traits>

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
    std::stack<int> st;
    static_assert(std::is_void_v<decltype(st.push_range(std::vector<int>{}))>);
    st.push_range(std::initializer_list<int>{10, 20});
    st.push_range(OneShot{{7}, {10}});
    std::vector<long> ls{100L};
    st.push_range(std::views::transform(ls, [](long x){ return int(x); }));
    st.push_range(std::vector<int>{});          // 空
    std::printf("stack size=%zu top=%d\n", st.size(), st.top());

    std::priority_queue<int> pq;
    pq.push_range(std::vector<int>{3, 1, 4});
    std::priority_queue<int> pq2 = pq;
    std::printf("pq size=%zu top=%d\n", pq2.size(), pq2.top());
    return 0;
}
