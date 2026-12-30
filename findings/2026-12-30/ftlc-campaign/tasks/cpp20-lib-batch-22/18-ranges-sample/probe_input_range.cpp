// probe_input_range: ranges::sample from a forward-only range (std::list)
// and into a back_insert_iterator.
#include <algorithm>
#include <cstdio>
#include <iterator>
#include <list>
#include <random>
#include <vector>
int main() {
  std::list<int> l{0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
  std::vector<int> out;
  std::mt19937 g(42);
  std::ranges::sample(l, std::back_inserter(out), 3, g);
  std::printf("n=%zu\n", out.size());
  std::vector<int> o(2, -1);
  std::ranges::sample(l.begin(), l.end(), o.begin(), 2, g);
  std::printf("iter=%d,%d\n", o[0] >= 0, o[1] >= 0);
  return 0;
}
