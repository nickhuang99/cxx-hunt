// cpp23-lib-batch-17 / formatter<basic_stacktrace> (P0881R7+P2693R1 utility/basic stacktrace/formatter)
#include <stacktrace>
#include <format>
#include <string>
#include <cstdio>
int main() {
  std::stacktrace st = std::stacktrace::current();
  std::string s = std::format("{}", st);
  std::string t = std::to_string(st);
  std::printf("same_as_to_string=%d nonempty=%d\n", (int)(s == t), (int)!s.empty());
}
