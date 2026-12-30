// std::make_format_args / std::make_wformat_args (C++20, P0645R10)
// cppreference: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/format/make_format_args.html
// Why: build the format-arg-store that vformat / vformat_to / basic_format_args consume.
#include <format>
#include <string>
#include <string_view>
#include <cstdio>

int main() {
  int i = 7; unsigned u = 2; std::string s = "s"; double d = 1.25; const char* cs = "cs";
  auto st = std::make_format_args(i, u, s, d, cs);
  std::format_args fa = st;
  const char* names[] = {"?", "?"};
  (void)names;
  for (size_t k = 0; k < 6; ++k) {
    const char* tag = "?";
    std::visit_format_arg([&](auto&& v) {
      using T = std::decay_t<decltype(v)>;
      if constexpr (std::is_same_v<T, int>) tag = "int";
      else if constexpr (std::is_same_v<T, unsigned>) tag = "uint";
      else if constexpr (std::is_same_v<T, std::string_view>) tag = "sv";
      else if constexpr (std::is_same_v<T, double>) tag = "dbl";
      else if constexpr (std::is_same_v<T, const char*>) tag = "cstr";
      else if constexpr (std::is_same_v<T, std::monostate>) tag = "mono";
    }, fa.get(k));
    printf("%s ", tag);
  }
  printf("\n");
  auto wst = std::make_wformat_args(i);
  std::wformat_args wa = wst;
  printf("w=%d|%s\n", (int)(bool)wa.get(0), std::vformat("{1:>3}", st).c_str());
  return 0;
}
