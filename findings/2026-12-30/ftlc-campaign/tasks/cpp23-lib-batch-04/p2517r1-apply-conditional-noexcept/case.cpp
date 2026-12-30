#include <tuple>
#include <utility>
#include <cstdio>
// P2517R1: std::apply gets a conditional noexcept specification
struct Throw { void operator()(int) const {} };
struct NoThrow { void operator()(int) const noexcept {} };
int main(){ std::tuple<int> t{1};
  std::printf("%d %d %d\n", (int)noexcept(std::apply(NoThrow{}, t)), (int)noexcept(std::apply(Throw{}, t)), (int)noexcept(std::apply([](int) noexcept {}, t))); }
