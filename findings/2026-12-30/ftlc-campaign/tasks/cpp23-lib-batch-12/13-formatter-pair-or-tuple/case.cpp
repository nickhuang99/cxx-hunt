// feature: std::formatter<std::pair<T1,T2>> / formatter<std::tuple<Ts...>> (P2286R8, C++23)
// page: utility/format/tuple_formatter (local: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/format/tuple_formatter.html)
// ISO: [format.formatter.spec] / [format.tuple] — pair/tuple 的格式化特化，默认括号 ()
// why: 允许 std::format("{}", std::pair{1,2}) / std::tuple 直接得到 "(1, 2)" 文本表示，
//      原 C++20 的 std::formatter 只能格式化基础/字符串/指针类型。
// case: 典型用法（pair/tuple 默认格式化）；m(映射)与 n(无括号无分隔)格式说明
//       + 边界（宽度/对齐 tuple-fill-and-align；不可格式化元素类型 → 非 formattable）
#include <format>
#include <tuple>
#include <utility>
#include <string>
#include <cstdio>
#include <cstddef>

int main() {
    // (1) 典型: pair / tuple 默认格式 (1, 2)
    std::string p = std::format("{}", std::pair{1, 2});
    std::string t = std::format("{}", std::tuple{1, 2, 3});

    // (2) 典型: 格式说明 m → 无括号 + ": " 分隔 (仅 sizeof...==2)
    std::string pm = std::format("{:m}", std::pair{1, 2});

    // (3) 典型: 格式说明 n → 无括号无分隔
    std::string tn = std::format("{:n}", std::tuple{1, 2, 3});

    // (4) 边界: 字符串元素（pair<int,string>）
    std::string ps = std::format("{}", std::pair<int, std::string>{7, "x"});

    // (5) 边界: 空 tuple
    std::string te = std::format("{}", std::tuple<>{});

    std::printf("p=%s t=%s pm=%s tn=%s ps=%s te=%s\n",
                p.c_str(), t.c_str(), pm.c_str(), tn.c_str(), ps.c_str(), te.c_str());
    return 0;
}
