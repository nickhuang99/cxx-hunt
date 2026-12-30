// basic_format_args<Context> / format_args / wformat_args (C++20)
// cppreference: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/format/basic_format_args.html
// Why: type-erased view of the argument pack, handed to vformat / vformat_to / formatter::format.
#include <format>
#include <string>
#include <cstdio>

int main() {
  int i = 7; std::string s = "s"; double d = 1.25;
  auto st = std::make_format_args(i, s, d);
  std::format_args a = st;
  const std::format_args& cfa = a;
  for (size_t k = 0; k < 5; ++k) printf("[%zu:%d]", k, (int)(bool)cfa.get(k));
  printf("\n");
  printf("%s|%s\n", std::vformat("{0}-{0}-{2}", a).c_str(),
         std::vformat("{1}", st).c_str());
  printf("wargs_size=%zu\n", sizeof(std::wformat_args));
  return 0;
}
