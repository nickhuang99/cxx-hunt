// feature: std::unexpected (P0323R12, C++23)
// page: utility/expected/unexpected  (local: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/expected/unexpected.html)
// why: C++17 的 std::expected 提案需要一个独立的「错误值」包装器，使
//      expected<T,E> 的构造/比较/返回错误（return std::unexpected(e)）不依赖 E 的
//      可默认构造性，并能被 CTAD 与 ADL operator== 使用。
// case: 典型用法（CTAD、error()、ADL ==/swap、返回 unexpected 的工厂）
//       + 边界（move-only 的 E、与 expected 比较、!= 合成）
#include <expected>
#include <utility>
#include <memory>
#include <cstdio>
#include <type_traits>

[[nodiscard]] std::expected<int, int> fail_with(int v) {
    return std::unexpected(v);
}

int main() {
    // (1) CTAD: unexpected(E) -> unexpected<E>
    std::unexpected u1(7);
    static_assert(std::is_same_v<decltype(u1), std::unexpected<int>>);
    std::unexpected<int> u2(7);

    // (2) error() + ADL operator== / swap
    bool err_ok = (u1.error() == 7);
    bool eq_ok  = (u1 == u2);
    bool ne_ok  = (u1 != std::unexpected(8));
    std::unexpected<int> u3(9);
    using std::swap;
    swap(u1, u3);
    bool swap_ok = (u1.error() == 9) && (u3.error() == 7);

    // (3) expected + unexpected 互比 与 工厂返回
    auto ex = fail_with(9);
    bool ex_err = !ex.has_value() && (ex.error() == 9);
    bool ex_cmp = (ex == std::unexpected(9));

    // (4) 边界: move-only 的 E（不可拷贝，仍能构造 unexpected 并移出）
    std::unexpected<std::unique_ptr<int>> um(std::make_unique<int>(42));
    auto moved = std::move(um).error();
    bool move_only_ok = moved && (*moved == 42);

    // (5) 边界: unexpected 自身可拷贝（E 可拷贝时）
    bool copy_ok = std::is_copy_constructible_v<std::unexpected<int>>;

    std::printf("err=%d eq=%d ne=%d swap=%d ex_err=%d ex_cmp=%d move=%d copy=%d\n",
                (int)err_ok, (int)eq_ok, (int)ne_ok, (int)swap_ok,
                (int)ex_err, (int)ex_cmp, (int)move_only_ok, (int)copy_ok);
    return 0;
}
