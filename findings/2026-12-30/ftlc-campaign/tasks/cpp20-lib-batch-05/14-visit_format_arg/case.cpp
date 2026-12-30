// std::visit_format_arg (C++20, P0645R10; deprecated in C++26)
// cppreference: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/format/visit_format_arg.html
// Why: single-dispatch visitor over the type-erased basic_format_arg alternative.
#include <format>
#include <string>
#include <cstdio>

int main() {
  int i = 5; double d = 2.5; const char* cs = "hi"; std::string ss = "yy";
  auto st = std::make_format_args(i, d, cs, ss);
  std::format_args a = st;
  auto show = [](auto&& v) -> int {
    using T = std::decay_t<decltype(v)>;
    if constexpr (std::is_same_v<T, int>) { printf("int=%d ", v); return 1; }
    else if constexpr (std::is_same_v<T, double>) { printf("dbl=%g ", v); return 2; }
    else if constexpr (std::is_same_v<T, const char*>) { printf("cstr=%s ", v); return 3; }
    else if constexpr (std::is_same_v<T, std::string_view>) { printf("sv=%.*s ", (int)v.size(), v.data()); return 4; }
    else if constexpr (std::is_same_v<T, std::monostate>) { printf("mono "); return 0; }
    else { printf("other "); return -1; }
  };
  int sum = 0;
  for (size_t k = 0; k < 5; ++k) sum += std::visit_format_arg(show, a.get(k));
  printf("|sum=%d\n", sum);
  int r = std::visit_format_arg([](auto&& v) -> int {
    using T = std::decay_t<decltype(v)>;
    if constexpr (std::is_same_v<T, int>) return v * 2;
    else return -1;
  }, a.get(0));
  printf("ret=%d\n", r);
  std::basic_format_arg<std::format_context> empty;
  printf("empty=%d\n", std::visit_format_arg(show, empty));
  return 0;
}
