// std::format_error (C++20, P0645R10)
// cppreference: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/format/format_error.html
// Why: domain exception for invalid format strings / format failures during formatting.
#include <format>
#include <string>
#include <stdexcept>
#include <cstdio>

int main() {
  std::format_error e1("boom"), e2(std::string("bang"));
  std::format_error e3 = e1;
  printf("%s|%s|%s\n", e1.what(), e2.what(), e3.what());
  printf("base=%d\n", (int)std::is_base_of_v<std::runtime_error, std::format_error>);
  int a = 1;
  const char* fmts[] = {"{", "}", "{:s}", "{} {}", "{0} {}"};
  for (const char* f : fmts) {
    std::string fstr = f;
    try {
      std::string r = std::vformat(fstr, std::make_format_args(a));
      printf("ok[%s]", r.c_str());
    } catch (const std::format_error& e) {
      printf("err[%d]", (int)(e.what() && *e.what()));
    }
    try { (void)std::vformat(fstr, std::make_format_args(a)); }
    catch (const std::runtime_error&) { printf("rt "); }
  }
  printf("\n");
  return 0;
}
