#include <format>
#include <string>
#include <cstdio>
struct Point { int x, y; };
template<> struct std::formatter<Point> {
  bool upper = false;
  constexpr auto parse(std::format_parse_context& ctx) {
    auto it = ctx.begin();
    for (; it != ctx.end() && *it != '}'; ++it) { if (*it == 'u') upper = true; }
    return it;
  }
  auto format(const Point& p, std::format_context& ctx) const {
    if (upper) return std::format_to(ctx.out(), "<{},{}>", p.x, p.y);
    return std::format_to(ctx.out(), "({},{})", p.x, p.y);
  }
};
int main() {
  printf("%s|%s|%s\n", std::format("{}", Point{1, 2}).c_str(),
         std::format("{:u}", Point{3, 4}).c_str(),
         std::format("p={}", Point{-1, 0}).c_str());
}
