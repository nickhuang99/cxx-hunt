// P2418R2: non-const-formattable (generator-like) types are formattable; formatter::format(T&) const is called on a const formatter
#include <format>
#include <cstdio>
#include <string>
struct Gen { int v = 0; };
template<> struct std::formatter<Gen, char> {
  constexpr auto parse(std::format_parse_context& ctx){ return ctx.begin(); }
  auto format(Gen& g, std::format_context& ctx) const { return std::format_to(ctx.out(), "G({})", g.v++); }
};
int main(){
  Gen g;
  std::string a = std::format("{}", g);
  std::string b = std::format("{}", g);
  printf("[%s][%s]\n", a.c_str(), b.c_str());
}
