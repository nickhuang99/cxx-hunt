// P0963R3: structured binding declaration as a condition (ISO C++26 [stmt.pre] / [dcl.struct.bind])
#include <cstdio>
#include <utility>
struct R { bool ok; int v; operator bool() const { return ok; } };
int main() {
    auto p = std::pair(true, 5);            // std::pair is NOT contextually convertible to bool
    if (auto [ok, v] = p; ok) std::printf("init-stmt %d\n", v);   // C++17 init-statement (not the feature)
    R r{true, 7};
    if (auto [ok, v] = r) std::printf("cond %d\n", v);          // P0963R3: declaration IS the condition
    return 0;
}
