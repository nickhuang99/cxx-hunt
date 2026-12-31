#include <format>
#include <string>
#include <cstdio>
struct X{ int v; };
template<> struct std::formatter<X> : std::formatter<int> {
  auto format(X x, std::format_context& ctx) const { return std::formatter<int>::format(x.v, ctx); }
};
int main(){ std::printf("f=[%s]\n", std::format("x={}", X{7}).c_str()); }
