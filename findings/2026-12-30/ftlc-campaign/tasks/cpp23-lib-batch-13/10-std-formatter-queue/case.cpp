// feature: std::formatter 特化可见性 / formattable 概念（std::formattable<std::queue<int>, char>）
// page: container/queue/formatter (local: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/queue/formatter.html)
// why: 规范要求 formatter<std::queue<...>, CharT> 只在 Formatter<Container, CharT> 可用时存在；
//      std::formattable<std::queue<int>, char> 必须为 true（更严格：仅当底层容器 formattable）。
// case: ① static_assert(std::formattable<std::queue<int>, char>)
//       ② 底层容器不可格式化（自定义类型无 formatter）→ queue<X> 也 formattable? 规范：仅当 formattable<Container>；
//          这里只测可用侧：formatter<queue<int>, char> 可解析并 format 到 wchar_t? 用 char + wchar_t
//       ③ format_to 到 std::string 缓冲 ④ 宽度/对齐与 range 规格
#include <format>
#include <queue>
#include <string>
#include <cstdio>
#include <iterator>

int main() {
    static_assert(std::formattable<std::queue<int>, char>);
    std::queue<int> q;
    q.push(5); q.push(6);
    std::string out;
    std::format_to(std::back_inserter(out), "v={}", q);
    std::string padded = std::format("{:*^20}", q);
    std::printf("out=%s padded=[%s]\n", out.c_str(), padded.c_str());
    return 0;
}
