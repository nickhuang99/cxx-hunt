// repro_min — ftlc: std::hash<std::stacktrace_entry> 无特化（[stacktrace.hash]）
#include <stacktrace>
#include <functional>
int main() {
    std::hash<std::stacktrace_entry> h;
    std::stacktrace_entry e{};
    return (int)(h(e) == h(e)) - 1;   // 返回 0
}
