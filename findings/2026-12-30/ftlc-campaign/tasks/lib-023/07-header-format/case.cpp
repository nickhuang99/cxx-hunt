#include <format>
#include <cstdio>
#include <string>
#include <string_view>
struct Point { int x, y; };
template<> struct std::formatter<Point> {
  constexpr auto parse(std::format_parse_context& ctx) { return ctx.begin(); }
  auto format(const Point& p, std::format_context& ctx) const {
    return std::format_to(ctx.out(), "({},{})", p.x, p.y);
  }
};
int main(){
  std::string a = std::format("{:>6}|{:<4}|{:^5}|{:05}|{:+}", std::string("hi"), 7, 9, 42, 3);
  std::printf("a=%s\n", a.c_str());
  std::string b = std::format("{:.3f} {:#x} {:b} {:o} {:e}", 3.14159, 255, 5, 8, 1234.5);
  std::printf("b=%s\n", b.c_str());
  char buf[64]; auto r = std::format_to(buf, "{}", 12345); *r = 0;
  std::printf("to=%s n=%ld\n", buf, (long)(r-buf));
  char small[4]; auto rn = std::format_to_n(small, 3, "{}", 123456);
  std::printf("ton=%zu out=%.*s\n", rn.size, (int)(rn.out - small), small);
  std::printf("size=%zu\n", std::formatted_size("{}", 9876543210LL));
  int one = 1; const char* two = "two";
  auto vs = std::vformat("{} and {}", std::make_format_args(one, two));
  std::printf("v=%s\n", vs.c_str());
  std::printf("pt=%s\n", std::format("{}", Point{3,4}).c_str());
  try { std::string_view pat = "{:d}"; (void)std::vformat(pat, std::make_format_args(one)); }
  catch (const std::format_error& e) { std::printf("err=%d\n", (int)(std::string_view(e.what()).size()>0)); }
}
