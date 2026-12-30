// probe: string_view UDL ("sv"), hash, swap, UTF-8 byte size
#include <string_view>
#include <string>
#include <functional>
#include <cstdio>
using namespace std::literals;
int main(){
  std::string_view sv = "hello"sv;
  std::string s(sv);
  std::printf("%s %d\n", s.c_str(), (int)(std::hash<std::string_view>{}(sv) == std::hash<std::string>{}(s)));
  std::string_view a = "ab", b = "cd";
  std::swap(a, b);
  std::printf("%.*s %.*s\n", (int)a.size(), a.data(), (int)b.size(), b.data());
  std::printf("%zu %zu\n", std::string_view("\xC3\xA9").size(), sv.rfind('l'));
  constexpr std::string_view c = "xy"sv;
  static_assert(c.size() == 2, "");
  return 0;
}
