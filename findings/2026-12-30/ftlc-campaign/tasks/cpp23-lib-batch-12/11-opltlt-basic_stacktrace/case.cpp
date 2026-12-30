// feature: operator<<(std::ostream&, const std::basic_stacktrace&) (P0881R7, C++23)
// page: utility/basic_stacktrace/operator_ltlt (local: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/basic_stacktrace/operator_ltlt.html)
// ISO: [stacktrace.ops] — template<class Allocator> ostream& operator<<(ostream& os, const basic_stacktrace<Allocator>& st);
//     等价于 return os << std::to_string(st);
// why: 让整条回溯可直接流进日志（std::cout << std::stacktrace::current()）。
// case: 典型用法（ostringstream << 空 stacktrace 与 to_string 一致）
//       + 边界（返回 os 引用可链式；current() 流输出）
#include <stacktrace>
#include <sstream>
#include <string>
#include <cstdio>

int main() {
    std::stacktrace empty;

    // (1) 典型: 与 to_string 结果一致
    std::ostringstream oss;
    oss << empty;
    bool same_as_to_string = (oss.str() == std::to_string(empty));

    // (2) 边界: 返回 os 引用可链式
    std::ostringstream o2;
    o2 << "A:" << empty << ":B";
    std::string s2 = o2.str();
    bool chain_ok = s2.rfind("A:", 0) == 0 && s2.substr(s2.size() - 2) == ":B";

    // (3) 典型: current() 的流输出（同一对象比较，地址一致）
    auto cur = std::stacktrace::current();
    std::ostringstream o3;
    o3 << cur;
    bool cur_ok = (o3.str() == std::to_string(cur));

    std::printf("same_as_to_string=%d chain=%d cur_ok=%d\n",
                (int)same_as_to_string, (int)chain_ok, (int)cur_ok);
    return 0;
}
