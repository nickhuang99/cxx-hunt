// feature: operator<<(std::ostream&, const std::stacktrace_entry&) (P0881R7, C++23)
// page: utility/stacktrace_entry/operator_ltlt (local: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/stacktrace_entry/operator_ltlt.html)
// ISO: [stacktrace.entry.obs] — ostream& operator<<(ostream& os, const stacktrace_entry& f);
//     等价于 return os << std::to_string(f);
// why: 让单帧可直接流进日志流（std::cout/std::cerr/ostringstream），与 to_string 一致。
// case: 典型用法（ostringstream << 空帧，等于 to_string 结果）
//       + 边界（返回 os 引用以支持链式；空帧不抛）
#include <stacktrace>
#include <sstream>
#include <string>
#include <cstdio>

int main() {
    std::stacktrace_entry empty{};

    // (1) 典型: 经 ostringstream
    std::ostringstream oss;
    oss << empty;
    bool same_as_to_string = (oss.str() == std::to_string(empty));

    // (2) 边界: 返回 os 引用可链式（"pre:" << f << ":post"）
    std::ostringstream oss2;
    oss2 << "pre:" << empty << ":post";
    std::string s2 = oss2.str();
    bool chain_ok = s2.rfind("pre:", 0) == 0 && s2.substr(s2.size() - 5) == ":post";

    // (3) 典型: current() 非空时逐帧 <<（stub 下不进入）
    auto st = std::stacktrace::current();
    bool perframe_ok = true;
    if (!st.empty()) {
        std::ostringstream o;
        for (const auto& f : st) o << f << '\n';
        perframe_ok = !o.str().empty();
    }

    std::printf("same_as_to_string=%d chain=%d perframe_ok=%d\n",
                (int)same_as_to_string, (int)chain_ok, (int)perframe_ok);
    return 0;
}
