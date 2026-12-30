// feature: std::formatter<R> for ranges (P2286R8, C++23)
// page: utility/format/ranges_formatter (local: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/format/ranges_formatter.html)
// ISO: [format.formatter.spec] / [format.range.fmtdef] — range 的 formatter 特化
// why: C++20 的 std::format 不能格式化容器；C++23 给 range 提供默认 formatter，
//      按 sequence/set/map/string 种类输出 [a, b]、{a, b}、{k: v}。
// case: 典型用法（vector<int>、string、map）；边界（空 range、n 格式、范围宽度/对齐）
#include <format>
#include <vector>
#include <string>
#include <map>
#include <list>
#include <cstdio>
#include <cstddef>

int main() {
    // (1) 典型: vector<int> → [1, 2, 3]
    std::string v = std::format("{}", std::vector<int>{1, 2, 3});

    // (2) 典型: std::string（string range）
    std::string s = std::format("{}", std::string("abc"));

    // (3) 典型: map → {1: 2}
    std::string m = std::format("{}", std::map<int, int>{{1, 2}});

    // (4) 边界: 空 vector → []
    std::string ve = std::format("{}", std::vector<int>{});

    // (5) 边界: n 格式（无括号无分隔）
    std::string vn = std::format("{:n}", std::vector<int>{4, 5});

    // (6) 边界: list（非随机访问 range）
    std::string l = std::format("{}", std::list<int>{6, 7});

    std::printf("v=%s s=%s m=%s ve=%s vn=%s l=%s\n",
                v.c_str(), s.c_str(), m.c_str(), ve.c_str(), vn.c_str(), l.c_str());
    return 0;
}
