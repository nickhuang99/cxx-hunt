#include <format>
#include <cstdio>
#include <string>
int main(){
  // P2637R3: member basic_format_arg::visit() replaces visit_format_arg
  std::basic_format_arg<std::format_context> a{};
  int r = a.visit([](auto&& v) -> int {
    using T = std::remove_cvref_t<decltype(v)>;
    return std::is_same_v<T, std::monostate> ? 7 : 0;
  });
  std::printf("monostate_visit=%d\n", r);
  int r2 = std::visit_format_arg([](auto&& v) -> int {
    using T = std::remove_cvref_t<decltype(v)>;
    return std::is_same_v<T, std::monostate> ? 9 : 0;
  }, a);
  std::printf("visit_format_arg=%d\n", r2);
}
