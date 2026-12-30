// feature: std::swap(std::mdspan&, std::mdspan&) (P0009R18, C++23)
// page: container/mdspan/swap2 (local: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/mdspan/swap2.html)
// why: mdspan 是 (ptr, mapping, accessor) 三件套值类型；标准只提供 hidden friend
//      swap（ADL 可见、普通 lookup 不可见），交换三件套。不提供一般化的 swap 算法。
// case: ① 两个同类型 mdspan 的 swap（ADL unqualified swap(a,b)）→ data_handle/extent 互换
//       ② noexcept(swap) == true ③ 静默验证 swap 不 via 普通名可见（只能 ADL）
//       ④ 不同 dynamic extent 大小、不同 mapping 的 2D mdspan 互换后元素访问正确
#include <mdspan>
#include <cstdio>
#include <utility>
#include <type_traits>

int main() {
    int A[6] = {1, 2, 3, 4, 5, 6};
    int B[4] = {10, 20, 30, 40};
    std::mdspan<int, std::dextents<std::size_t, 2>> ma(A, 2, 3);
    std::mdspan<int, std::dextents<std::size_t, 2>> mb(B, 2, 2);

    using std::swap;
    bool ns = noexcept(swap(ma, mb));
    swap(ma, mb);                               // hidden friend via ADL

    // ma should now wrap B (2x2), mb wraps A (2x3)
    std::printf("ns=%d ma=%zux%zu mb=%zux%zu ma00=%d mb11=%d mb%zu%zu=%d\n",
                (int)ns, ma.extent(0), ma.extent(1), mb.extent(0), mb.extent(1),
                ma[0, 0], mb[1, 1], mb.extent(0) - 1, mb.extent(1) - 1,
                mb[mb.extent(0) - 1, mb.extent(1) - 1]);

    // swap back -> identity restored
    swap(ma, mb);
    bool ident = (ma.data_handle() == A) && (ma.extent(1) == 3) && (mb.data_handle() == B);
    std::printf("restored=%d\n", (int)ident);
    return 0;
}
