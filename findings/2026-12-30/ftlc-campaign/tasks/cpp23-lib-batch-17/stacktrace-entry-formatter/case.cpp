// cpp23-lib-batch-17 / formatter<stacktrace_entry> (P0881R7+P2693R1 utility/stacktrace entry/formatter)
#include <stacktrace>
#include <format>
#include <string>
#include <cstdio>
int main() {
  std::stacktrace st = std::stacktrace::current();
  std::stacktrace_entry e = *st.begin();
  std::string s = std::format("{}", e);
  std::string w = std::format("{:>60}", e);
  std::string t = std::to_string(e);
  std::printf("eq_to_string=%d width_pad=%d wsize=%zu nonempty=%d\n",
              (int)(s == t), (int)(w.size() == 60), w.size(), (int)!s.empty());
}
