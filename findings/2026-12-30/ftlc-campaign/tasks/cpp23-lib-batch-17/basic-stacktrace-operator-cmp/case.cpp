// cpp23-lib-batch-17 / basic_stacktrace operator== / operator<=> (P0881R7 [stacktrace.basic.nonmem] utility/basic stacktrace/operator cmp)
#include <stacktrace>
#include <compare>
#include <cstdio>
int main() {
  std::stacktrace a = std::stacktrace::current();
  std::stacktrace b = std::stacktrace::current();
  std::stacktrace e1, e2;
  std::strong_ordering c1 = (a <=> b);
  std::printf("empty_eq=%d empty_cmp0=%d self_eq=%d cur_eq=%d cmp_eq=%d size_ge1=%d\n",
              (int)(e1 == e2), (int)((e1 <=> e2) == 0), (int)(a == a), (int)(a == b), (int)(c1 == 0),
              (int)(a.size() >= 1));
  std::printf("ne=%d le=%d ge=%d\n", (int)(e1 != e2), (int)(e1 <= e2), (int)(e1 >= e2));
}
