// feature: operator==(std::expected) (P0323R12, C++23)
// page: utility/expected/operator_cmp (local: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/expected/operator_cmp.html)
// ISO: [expected.object.eq]/[expected.void.eq] — expected 与 expected、expected 与值、expected 与 unexpected 的比较
// why: expected 的可比语义：相等当且仅当 has_value 相同且所含值/错误相等；
//      并允许直接与 T 或 unexpected<E> 比较（x == 5, x == unexpected(3)）。
// case: 典型用法（值-值、错-错、值-错、与 T、与 unexpected、!= 合成）
//       + 边界（void 特化比较）
#include <expected>
#include <string>
#include <cstdio>
#include <utility>

int main() {
    std::expected<int, std::string> v1 = 5, v2 = 5, v3 = 6;
    std::expected<int, std::string> e1 = std::unexpected("a"), e2 = std::unexpected("a"), e3 = std::unexpected("b");

    bool vv = (v1 == v2) && !(v1 == v3);
    bool ee = (e1 == e2) && !(e1 == e3);
    bool ve = !(v1 == e1);
    bool with_val = (v1 == 5) && (5 == v1) && !(v1 == 6);
    bool with_unexp = (e1 == std::unexpected<std::string>("a"))
                   && (std::unexpected<std::string>("a") == e1)
                   && !(e1 == std::unexpected<std::string>("b"));
    bool neq = (v1 != v3) && (e1 != e3);

    // 边界: void 特化
    std::expected<void, int> va, vb;
    std::expected<void, int> ev1 = std::unexpected(1), ev2 = std::unexpected(1), ev3 = std::unexpected(2);
    bool vv_void = (va == vb) && (va != ev1);
    bool ee_void = (ev1 == ev2) && (ev1 != ev3);

    std::printf("vv=%d ee=%d ve=%d val=%d unexp=%d neq=%d vvoid=%d evoid=%d\n",
                (int)vv, (int)ee, (int)ve, (int)with_val, (int)with_unexp,
                (int)neq, (int)vv_void, (int)ee_void);
    return 0;
}
