// feature: std::unexpect / std::unexpect_t (P0323R12, C++23)
// page: utility/expected/unexpect_t (local: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/expected/unexpect_t.html)
// ISO: [expected.syn] 22.8.2: struct unexpect_t { explicit unexpect_t() = default; };
//      inline constexpr unexpect_t unexpect{};
// why: expected 的 in-place 错误构造需要与值构造不歧义的标签，unexpect_t 是它的类型，
//      unexpect 是全局常量，因此 expected<T,E>(std::unexpect, args...) 才能选到错误构造。
// case: 典型用法（expected<T,E> 与 expected<void,E> 的 unexpect 构造）
//       + 边界（unexpect_t 构造语义、constexpr 常量、标签消歧）
#include <expected>
#include <string>
#include <cstdio>
#include <type_traits>
#include <utility>

int main() {
    // (1) 典型: expected<int, std::string> 经 unexpect 构造错误值
    std::expected<int, std::string> e1(std::unexpect, "err1");
    bool e1_ok = !e1.has_value() && e1.error() == "err1";

    // (2) 边界: unexpect_t 是空的结构体类型，unexpect 是 constexpr 常量
    static_assert(std::is_same_v<std::remove_cvref_t<decltype(std::unexpect)>, std::unexpect_t>);
    static_assert(std::is_empty_v<std::unexpect_t>);
    constexpr std::unexpect_t copy = std::unexpect;   // 可拷贝
    (void)copy;

    // (3) 边界: unexpect_t 默认构造存在（explicit 默认构造 -> is_default_constructible 为 true）
    bool explicit_ctor = std::is_default_constructible_v<std::unexpect_t>;
    static_assert(std::is_default_constructible_v<std::unexpect_t>);

    // (4) 边界: expected<void,E>(unexpect, ...) 也选到错误构造
    std::expected<void, int> e2(std::unexpect, 9);
    bool e2_ok = !e2.has_value() && e2.error() == 9;

    // (5) 边界: unexpect 构造不会走值构造（T 有与 E 相同的 ctor 形参时以标签消歧）
    std::expected<std::string, int> e3(std::unexpect, 5);
    bool e3_ok = !e3.has_value() && e3.error() == 5;

    std::printf("e1=%d explicit=%d e2=%d e3=%d\n",
                (int)e1_ok, (int)explicit_ctor, (int)e2_ok, (int)e3_ok);
    return 0;
}
