#include <source_location>
#include <cstdio>
#include <string_view>
#include <type_traits>
constexpr std::source_location cur(std::source_location loc = std::source_location::current()) { return loc; }
int main(){
  auto a = std::source_location::current();
  std::printf("line=%u colpos=%d file_ok=%d\n", a.line(), (int)(a.column()>0),
     (int)(std::string_view(a.file_name()).find("03.cpp") != std::string_view::npos));
  std::string_view fn(a.function_name());
  std::printf("fn_ok=%d\n", (int)(fn.find("main") != std::string_view::npos));
  auto b = cur();
  std::printf("cur_line=%u colpos=%d\n", b.line(), (int)(b.column()>0));
  constexpr std::source_location d{};
  std::printf("default=%u %u file_empty=%d\n", d.line(), d.column(), (int)(std::string_view(d.file_name()).empty()));
  std::printf("traits=%d %d\n", (int)std::is_nothrow_default_constructible_v<std::source_location>,
    (int)std::is_trivially_copyable_v<std::source_location>);
  auto c = a;
  std::printf("copy=%u\n", c.line());
}
