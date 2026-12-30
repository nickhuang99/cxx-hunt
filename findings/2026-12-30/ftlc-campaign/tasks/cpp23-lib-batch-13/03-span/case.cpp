// feature: std::span — C++23 additions: const_iterator / const_reverse_iterator
//          + cbegin/cend/crbegin/crend (P2278R4? no — P1391R4 span; C++23 member table)
// page: container/span (local: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/span.html)
// why: C++20 的 span 只有 iterator/reverse_iterator；C++23 补上 const_iterator /
//      const_reverse_iterator 与 cbegin/cend/crbegin/crend，使 span 在 const 语境下可读
//      （且 const view 不被误判为可变）。
// case: ① span<int> s; s.cbegin() 类型 == std::const_iterator<span<int>::iterator>
//       ② 写 mutable 元素后 crbegin/crend 反向读 ③ const span ④ 空 span 边界 ⑤ size_bytes
//       ⑥ std::span<T, N> 固定 extent + CTAD
#include <span>
#include <cstdio>
#include <iterator>
#include <type_traits>
#include <array>

int main() {
    int a[5] = {1, 2, 3, 4, 5};
    std::span<int> s(a);
    static_assert(std::is_same_v<std::span<int>::const_iterator,
                                 std::const_iterator<std::span<int>::iterator>>);
    static_assert(std::is_same_v<std::span<int>::const_reverse_iterator,
                                 std::const_iterator<std::span<int>::reverse_iterator>>);

    // 写后经 cbegin/cend 读
    *s.begin() = 100;
    int sum = 0;
    for (auto it = s.cbegin(); it != s.cend(); ++it) sum += *it;

    // 反向
    int rsum = 0;
    for (auto it = s.crbegin(); it != s.crend(); ++it) rsum += *it;

    // const span 上下文
    const std::span<int> cs(a + 1, 3);
    int cfirst = *cs.cbegin(), clast = *(cs.cend() - 1);

    // 固定 extent + CTAD
    std::span<int, 5> fx(a);
    std::span ctad(fx);
    static_assert(decltype(ctad)::extent == 5);

    // 空 span 边界
    std::span<int> es(a, 0);
    bool empty_ok = (es.cbegin() == es.cend()) && (es.crbegin() == es.crend()) && es.empty();

    std::printf("sum=%d rsum=%d cfirst=%d clast=%d bytes=%zu ctad=%zu empty=%d\n",
                sum, rsum, cfirst, clast, cs.size_bytes(), ctad.size(), (int)empty_ok);
    return 0;
}
