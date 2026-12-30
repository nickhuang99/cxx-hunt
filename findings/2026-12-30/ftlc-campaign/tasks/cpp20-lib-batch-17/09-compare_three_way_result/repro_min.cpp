// repro_min: compare_three_way_result_t<T> for a type without <=> must be ill-formed
#include <compare>
#include <cstdio>
struct NoSuch {};
int main() {
  using T = std::compare_three_way_result_t<NoSuch>;
  std::printf("%zu\n", sizeof(T));
  return 0;
}
