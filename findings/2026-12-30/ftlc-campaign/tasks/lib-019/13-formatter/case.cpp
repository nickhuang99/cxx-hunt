#include <format>
#include <string>
#include <cstdio>
struct Box { int v; };
template<> struct std::formatter<Box> {
  int width = 0;
  constexpr auto parse(std::format_parse_context& ctx) {
    auto it = ctx.begin();
    if (it != ctx.end() && *it >= '0' && *it <= '9') { width = *it - '0'; ++it; }
    return it;
  }
  template<class FmtCtx> auto format(const Box& b, FmtCtx& ctx) const {
    if (width) return std::format_to(ctx.out(), "{:>{}}", b.v, width);
    return std::format_to(ctx.out(), "{}", b.v);
  }
  template<class FmtCtx> auto format(Box& b, FmtCtx& ctx) const {
    return format(static_cast<const Box&>(b), ctx);
  }
};
int main() {
  Box b{7};
  const Box cb{3};
  printf("%s|%s|%s\n", std::format("{:4}", b).c_str(), std::format("{}", cb).c_str(),
         std::format("[{:2}]", Box{11}).c_str());
}
