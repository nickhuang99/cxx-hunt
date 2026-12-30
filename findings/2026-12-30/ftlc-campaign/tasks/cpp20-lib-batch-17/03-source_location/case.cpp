// std::source_location (P1208R6) — -std=c++20
#include <source_location>
#include <iostream>
#include <string_view>
static void log(const std::string_view msg,
                const std::source_location loc = std::source_location::current()) {
  std::cout << msg << "|line=" << loc.line()
            << "|col>0=" << (loc.column() > 0 ? 1 : 0)
            << "|func_nonempty=" << (loc.function_name()[0] != '\0' ? 1 : 0)
            << "|fn_suffix=" << std::string_view(loc.function_name()).substr(0, 15) << "\n";
}
consteval std::source_location caller_here(std::source_location l = std::source_location::current()) { return l; }
template <class T> struct wrapper {
  static std::source_location here(std::source_location l = std::source_location::current()) { return l; }
};
int main() {
  auto here = std::source_location::current();
  std::cout << "line=" << here.line() << " col>0=" << (here.column() > 0) << "\n";
  const char* fn = here.file_name();
  std::cout << "file_nonempty=" << (fn && fn[0] ? 1 : 0) << " file_has_dotcpp="
            << (std::string_view(fn).find(".cpp") != std::string_view::npos ? 1 : 0) << "\n";
  log("a");
  log("b");
  auto l2 = caller_here();
  std::cout << "consteval_line=" << (l2.line() > 0) << "\n";
  auto l3 = wrapper<int>::here();
  std::cout << "template_line=" << (l3.line() > 0) << " func_nonempty="
            << (l3.function_name()[0] != '\0') << "\n";
  // default-constructed is valid (unspecified values), copyable, equality absent in C++20
  std::source_location d;
  std::source_location c = d;
  std::cout << "copy_ok=1 line_uint=" << (static_cast<unsigned>(c.line()) <= 0xFFFFFFFFu) << "\n";
  // source_location is a literal-ish trivially copyable type in C++20 implementations
  std::cout << "size>0=" << (sizeof(std::source_location) > 0) << "\n";
  return 0;
}
