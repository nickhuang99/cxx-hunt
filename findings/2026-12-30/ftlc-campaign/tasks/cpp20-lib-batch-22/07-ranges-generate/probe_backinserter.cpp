// probe_backinserter: output_iterator forms with std::back_insert_iterator
// (a non-pointer output iterator) for copy-like ranges algorithms.
#include <algorithm>
#include <cstdio>
#include <iterator>
#include <vector>
int main() {
  std::vector<int> a{1, 2, 2, 3, 2};
  std::vector<int> out;
  std::ranges::remove_copy(a, std::back_inserter(out), 2);
  std::vector<int> u;
  std::ranges::unique_copy(a, std::back_inserter(u));
  std::vector<int> rv;
  std::ranges::reverse_copy(a, std::back_inserter(rv));
  std::vector<int> rc;
  std::ranges::replace_copy(a, std::back_inserter(rc), 2, 9);
  std::vector<int> rot;
  std::ranges::rotate_copy(a, a.begin() + 2, std::back_inserter(rot));
  std::printf("rc=%zu u=%zu rv=%zu rep=%zu rot=%zu\n", out.size(), u.size(), rv.size(), rc.size(), rot.size());
  for (int x : rv) std::printf("%d", x);
  std::printf(" ");
  for (int x : rot) std::printf("%d", x);
  std::printf("\n");
  return 0;
}
