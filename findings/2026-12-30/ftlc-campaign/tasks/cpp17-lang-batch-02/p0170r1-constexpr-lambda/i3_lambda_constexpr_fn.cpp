#include <cstdio>
constexpr int run(int n) { auto f = [](int x) constexpr { return x + 1; }; return f(n) * 2; }
static_assert(run(3) == 8, "constexpr lambda in constexpr function");
int main(){ std::printf("%d\n", run(3)); return 0; }
