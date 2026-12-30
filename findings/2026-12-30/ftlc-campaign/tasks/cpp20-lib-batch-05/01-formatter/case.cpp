// std::formatter<T, CharT> (C++20, P0645R10)
// cppreference: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/format/formatter.html
// Why: one customization point (parse + format) per type; built-in specializations cover arithmetic/strings/pointers.
#include <format>
#include <string>
#include <cstdio>

struct Point { int x, y; };
template <> struct std::formatter<Point> {
  char fill = ' '; int w = 0;
  constexpr auto parse(std::format_parse_context& ctx) {
    auto it = ctx.begin();
    if (it != ctx.end() && *it == '>') { fill = '>'; ++it; }
    while (it != ctx.end() && *it >= '0' && *it <= '9') { w = w * 10 + (*it - '0'); ++it; }
    return it;
  }
  auto format(const Point& p, std::format_context& ctx) const {
    return std::format_to(ctx.out(), "{}({},{})", w, p.x, p.y);
  }
};

int main() {
  printf("[%s]\n", std::format("{}", Point{1,2}).c_str());
  printf("[%s]\n", std::format("{:>5}", Point{3,4}).c_str());
  printf("[%s] [%s] [%s]\n", std::format("{}", 42).c_str(),
         std::format("{:x}", 255).c_str(), std::format("{}", std::string("s")).c_str());
  return 0;
}
