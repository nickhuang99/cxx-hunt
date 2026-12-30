// P0881R7 + P2301R1 std::stacktrace
#include <stacktrace>
#include <cstdio>
#include <string>
__attribute__((noinline)) void inner() {
    auto st = std::stacktrace::current();
    bool nonempty = !st.empty();
    bool has_inner = nonempty && std::string(st[0].description()).find("inner") != std::string::npos;
    std::printf("nonempty=%d has_inner=%d\n", (int)nonempty, (int)has_inner);
}
int main() {
    inner();
    std::printf("total_ge1=%d\n", (int)(std::stacktrace::current().size() >= 1));
}
