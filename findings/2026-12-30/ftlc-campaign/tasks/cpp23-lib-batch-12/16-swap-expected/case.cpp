// feature: std::swap(std::expected) (P0323R12, C++23)
// page: utility/expected/swap2 (local: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/expected/swap2.html)
// ISO: [expected.swap] — constexpr void swap(expected& x, expected& y) noexcept(noexcept(x.swap(y)));
//      participates only if is_swappable_v<T> && is_swappable_v<E>
// why: 提供常量时间(相对)交换 expected 的两对象，遵守 std::swap 的两步 ADL 约定。
// case: 典型用法（值-值、值-错、错-错三种组合交换）
//       + 边界（expected<void,E> 交换、noexcept(SFINAE) 条件）
#include <expected>
#include <string>
#include <utility>
#include <cstdio>

int main() {
    // (1) 值-值
    std::expected<int, std::string> a = 1, b = 2;
    using std::swap;
    swap(a, b);
    bool vv = (a.value() == 2) && (b.value() == 1);

    // (2) 值-错混合
    std::expected<int, std::string> v = 7;
    std::expected<int, std::string> e = std::unexpected("bad");
    using std::swap;
    swap(v, e);
    bool mix = v.has_value() == false && v.error() == "bad"
            && e.has_value() == true && e.value() == 7;

    // (3) 错-错
    std::expected<int, std::string> e1 = std::unexpected("x"), e2 = std::unexpected("y");
    std::swap(e1, e2);
    bool ee = (e1.error() == "y") && (e2.error() == "x");

    // (4) 边界: expected<void,E> 也支持 swap
    std::expected<void, int> va, vb = std::unexpected(3);
    std::swap(va, vb);
    bool void_swap = (!va.has_value() && va.error() == 3) && vb.has_value();

    // (5) 边界: noexcept 传播
    std::expected<int, std::string> n1, n2;
    bool nothrow_n1 = noexcept(std::swap(n1, n2));

    std::printf("vv=%d mix=%d ee=%d void=%d nothrow=%d\n",
                (int)vv, (int)mix, (int)ee, (int)void_swap, (int)nothrow_n1);
    return 0;
}
