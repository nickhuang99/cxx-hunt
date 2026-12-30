// basic_format_string<CharT, Args...> / format_string / wformat_string (C++20)
// cppreference: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/format/basic_format_string.html
// Why: compile-time validation of format strings (consteval constructor) while storing only a view.
#include <format>
#include <string_view>
#include <cstdio>

int main() {
  std::format_string<int> fs("x={:>4}");
  std::string_view sv = fs.get();
  printf("[%.*s]\n", (int)sv.size(), sv.data());
  std::wformat_string<int> wfs(L"w={}");
  auto wsv = wfs.get();
  printf("ws=%zu\n", (size_t)wsv.size());
  printf("%s\n", std::format(fs, 7).c_str());
  return 0;
}
