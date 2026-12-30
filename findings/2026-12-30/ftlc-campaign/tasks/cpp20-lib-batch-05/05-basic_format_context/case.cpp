// basic_format_context<Out, CharT> / format_context / wformat_context (C++20)
// cppreference: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/format/basic_format_context.html
// Why: formatting state = output iterator + arguments; formatters read ctx.arg(i), ctx.out(), ctx.locale().
#include <format>
#include <string>
#include <locale>
#include <type_traits>
#include <cstdio>

struct Show { };
template <> struct std::formatter<Show> {
  int idx = 0;
  constexpr auto parse(std::format_parse_context& ctx) {
    auto it = ctx.begin();
    while (it != ctx.end() && *it >= '0' && *it <= '9') { idx = idx * 10 + (*it - '0'); ++it; }
    return it;
  }
  auto format(const Show&, std::format_context& ctx) const {
    auto a = ctx.arg((size_t)idx);
    const char* tag = "?";
    std::visit_format_arg([&](auto&& v) {
      using T = std::decay_t<decltype(v)>;
      if constexpr (std::is_same_v<T, int>) tag = "int";
      else if constexpr (std::is_same_v<T, std::string_view>) tag = "sv";
      else if constexpr (std::is_same_v<T, std::monostate>) tag = "mono";
    }, a);
    auto it = std::format_to(ctx.out(), "%s", tag);
    ctx.advance_to(it);
    return std::format_to(ctx.out(), "!");
  }
};

int main() {
  printf("%s\n", std::format("{0}{1}", Show{}, 7).c_str());
  std::string st = "ab";
  printf("%s\n", std::format("{0}{1}", Show{}, st).c_str());
  printf("type=%d fmt=%d w=%d\n",
    (int)std::is_same_v<std::format_context::char_type, char>,
    (int)std::is_same_v<std::format_context::formatter_type<int>, std::formatter<int, char>>,
    (int)std::is_same_v<std::wformat_context::char_type, wchar_t>);
  return 0;
}
