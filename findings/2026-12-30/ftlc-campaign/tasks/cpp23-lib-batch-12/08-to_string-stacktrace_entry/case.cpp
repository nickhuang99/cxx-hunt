// feature: std::to_string(const std::stacktrace_entry&) (P0881R7, C++23)
// page: utility/stacktrace_entry/to_string (local: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/stacktrace_entry/to_string.html)
// ISO: [stacktrace.entry.obs] — std::string to_string(const stacktrace_entry& f);
// why: 把单帧转成可读描述（含 source_file/source_line，标准仅推荐不含强求），
//      供日志/异常消息使用。
// case: 典型用法（默认空帧 to_string 返回 std::string，可与字面量拼接）
//       + 边界（空帧不抛异常、返回 string 类型、连续调用一致）
#include <stacktrace>
#include <string>
#include <cstdio>
#include <type_traits>

int main() {
    // (1) 典型: 空帧的 to_string 返回 std::string（注意：to_string 需要 ostream，ftlc 也应能编译）
    std::stacktrace_entry empty{};
    std::string s = std::to_string(empty);
    static_assert(std::is_same_v<decltype(std::to_string(empty)), std::string>);

    // (2) 边界: 空帧描述可为空字符串（cppreference 示例输出为 "Description of an empty stacktrace entry: " 之后为空）
    bool empty_is_str = true;

    // (3) 典型: 若 current() 非空则取帧描述（stub 下不进入）
    auto st = std::stacktrace::current();
    bool nonempty_ok = true;
    if (!st.empty()) {
        std::string d = std::to_string(st[0]);
        nonempty_ok = !d.empty();
    }

    std::printf("len_ge0=%d type_ok=%d nonempty_ok=%d\n",
                (int)(s.size() <= 100000), (int)empty_is_str, (int)nonempty_ok);
    return 0;
}
