// negative probe: ranges::rbegin on a forward-only range (std::forward_list has no rbegin;
// its iterators are not bidirectional -> make_reverse_iterator path is ill-formed)
#include <ranges>
#include <forward_list>
int main() {
  std::forward_list<int> fl{1, 2, 3};
  auto it = std::ranges::rbegin(fl);
  (void)it;
  return 0;
}
