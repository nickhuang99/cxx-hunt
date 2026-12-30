// P1032R1 vs P2273R3 probe: constexpr unique_ptr (C++23) accepted in ftlc under -std=c++20?
#include <memory>
#include <cstdio>
constexpr int f(){ auto p = std::make_unique<int>(41); *p += 1; return *p; }
int main(){ std::printf("%d\n", f()); }
