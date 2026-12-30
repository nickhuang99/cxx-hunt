// counter-probe: overflowing argument index in a runtime format string
// [format.string.general]/2 + [format.err.report]: an argument index must refer to an
// existing argument; an invalid format string must throw std::format_error.
// (Same defect as open issue #1043, here under -std=c++20.)
#include <format>
#include <cstdio>
int main() {
  int v = 7;
  try { std::string r = std::vformat("{18446744073709551616}", std::make_format_args(v)); printf("accepted [%s]\n", r.c_str()); }
  catch (const std::format_error&) { printf("rejected\n"); }
  return 0;
}
