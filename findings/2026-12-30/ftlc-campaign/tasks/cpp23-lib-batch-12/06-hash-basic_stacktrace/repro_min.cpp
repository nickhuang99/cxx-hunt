// repro_min — ftlc: std::hash<std::basic_stacktrace<A>> 无特化（[stacktrace.hash]）
#include <stacktrace>
#include <functional>
int main() {
    std::hash<std::stacktrace> h;
    std::stacktrace st;
    return (int)(h(st) == h(st)) - 1;  // 返回 0
}
