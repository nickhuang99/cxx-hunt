// feature: std::formatter<std::queue<T, Container, U...>, CharT> (P2286R8, C++23)
// page: container/queue/formatter (local: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/queue/formatter.html)
// why: C++23 给容器适配器加格式化器：std::format("{}", q) 输出底层容器的 range 格式
//      （元素以 ", " 分隔并加方括号），与 std::format 的 range 格式规则一致。
// case: ① std::format("{}", std::queue<int>) ② 格式说明符透传（如 "{::#x}"? 用 "^" / "::x" 试）
//       ③ 空队列 ④ 与 std::format("{}", std::queue<std::string>) ⑤ 嵌套在 range 里
#include <format>
#include <queue>
#include <string>
#include <cstdio>

int main() {
    std::queue<int> q;
    q.push_range(std::initializer_list<int>{1, 3, 2, 4});
    std::string s = std::format("{}", q);
    std::printf("q=[%s]\n", s.c_str());

    std::queue<int> eq;
    std::printf("empty=[%s]\n", std::format("{}", eq).c_str());

    std::queue<std::string> qs;
    qs.push("a"); qs.push("bb");
    std::printf("qs=[%s]\n", std::format("{}", qs).c_str());

    // 格式说明符：宽度 + 左对齐（range 格式透传）
    std::printf("pad=[%s]\n", std::format("{:>15}", q).c_str());
    return 0;
}
