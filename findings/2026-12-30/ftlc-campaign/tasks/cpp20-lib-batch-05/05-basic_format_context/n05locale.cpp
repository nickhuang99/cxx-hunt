// positive-but-rejected probe: [format.context] requires basic_format_context::locale()
#include <format>
#include <locale>
#include <cstdio>
struct L { };
template <> struct std::formatter<L> {
  constexpr auto parse(std::format_parse_context& ctx) { return ctx.begin(); }
  auto format(const L&, std::format_context& ctx) const {
    std::locale loc = ctx.locale();
    return std::format_to(ctx.out(), "L(%d)", (int)(loc.name().size() > 0));
  }
};
int main() { printf("%s\n", std::format("{}", L{}).c_str()); return 0; }
