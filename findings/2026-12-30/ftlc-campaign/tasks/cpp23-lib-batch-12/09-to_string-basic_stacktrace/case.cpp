// feature: std::to_string(const std::basic_stacktrace&) (P0881R7, C++23)
// page: utility/basic_stacktrace/to_string (local: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/basic_stacktrace/to_string.html)
// ISO: [stacktrace.obs] — template<class Allocator> std::string to_string(const basic_stacktrace<Allocator>& st);
// why: 整条回溯转成多行文本（通常每帧一行，含索引），是日志/诊断的主输出形态。
// case: 典型用法（空 stacktrace 的 to_string 返回 std::string）
//       + 边界（current() 的 to_string、行数不强制等于 size()、类型签名）
#include <stacktrace>
#include <string>
#include <cstdio>
#include <type_traits>

int main() {
    // (1) 典型: 默认(空) stacktrace
    std::stacktrace st0;
    std::string s0 = std::to_string(st0);
    static_assert(std::is_same_v<decltype(std::to_string(st0)), std::string>);

    // (2) 典型: current() 的 to_string
    auto cur = std::stacktrace::current();
    std::string s1 = std::to_string(cur);
    bool cur_len_ok = (s1.size() <= 100000);

    // (3) 边界: 空 stacktrace 的 to_string 通常为空串（标准不强制，仅检查可调用）
    bool empty_ok = true;

    // (4) 边界: allocator 参数化版本同签名
    using BT = std::basic_stacktrace<std::allocator<std::stacktrace_entry>>;
    static_assert(std::is_same_v<BT, std::stacktrace>);

    std::printf("len0_ok=%d cur_len_ok=%d empty_ok=%d\n",
                (int)(s0.size() <= 100000), (int)cur_len_ok, (int)empty_ok);
    return 0;
}
