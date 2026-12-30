// cpp23-lib-batch-17 / stacktrace_entry operator== / operator<=> (P0881R7 utility/stacktrace entry/operator cmp)
#include <stacktrace>
#include <compare>
#include <cstdio>
int main() {
  std::stacktrace_entry e1, e2;
  std::stacktrace st = std::stacktrace::current();
  std::stacktrace_entry cur = *st.begin();
  std::strong_ordering o = e1 <=> e2;
  std::strong_ordering o2 = cur <=> cur;
  std::printf("empty_eq=%d empty_cmp0=%d self_eq=%d cur_empty_ne=%d cur_cmp0=%d lt_self=%d\n",
              (int)(e1 == e2), (int)(o == 0), (int)(cur == cur), (int)(cur != e1), (int)(o2 == 0), (int)(cur < cur));
}
