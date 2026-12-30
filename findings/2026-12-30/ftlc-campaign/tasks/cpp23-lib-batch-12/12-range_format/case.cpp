// feature: std::range_format (P1634R1? / P2286R8 "Formatting Ranges", C++23)
// page: utility/format/range_format (local: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/format/range_format.html)
// ISO: [format.range.fmtkind] — enum class range_format { disabled, map, set, sequence, string, debug_string };
// why: 决定一个 range 类型如何被默认格式化（map→{k: v}, set→{a, b}, sequence→[a, b],
//      string→as string, debug_string→escaped）的枚举类型，供 format_kind 特化选用。
// case: 典型用法（枚举全部 6 个常量存在且互异；配合 <format> 里 range 的 format_kind 使用）
//       + 边界（枚举值比较、底层类型、format_kind 对 vector<int> 选 sequence）
#include <format>
#include <vector>
#include <map>
#include <string>
#include <cstdio>
#include <type_traits>

int main() {
    // (1) 6 个常量存在且互异
    auto a = std::range_format::disabled;
    auto b = std::range_format::map;
    auto c = std::range_format::set;
    auto d = std::range_format::sequence;
    auto e = std::range_format::string;
    auto f = std::range_format::debug_string;
    bool distinct = (a != b) && (b != c) && (c != d) && (d != e) && (e != f)
                 && (a != c) && (a != d) && (a != e) && (a != f);
    static_assert(std::is_enum_v<std::range_format>);

    // (2) 典型: format_kind 变量模板为 range 选格式
    auto k1 = std::format_kind<std::vector<int>>;
    bool seq_ok = (k1 == std::range_format::sequence);

    // (3) 典型: map-like range → format_kind == map（如果实现支持 map）
    auto k2 = std::format_kind<std::map<int, int>>;
    bool map_ok = (k2 == std::range_format::map);

    // (4) 典型: std::string 的默认格式化来自 range_formatter + string 种类
    std::string s = std::format("{}", std::string("hi"));
    bool str_ok = (s == "hi");

    std::printf("distinct=%d seq=%d map=%d str_ok=%d\n",
                (int)distinct, (int)seq_ok, (int)map_ok, (int)str_ok);
    return 0;
}
