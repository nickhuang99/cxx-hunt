// multimap non-member functions (C++20, [multimap.nonmembers] / P1614R2)
// why: the multimap page's Non-member table: C++20 operator== (equal() semantics:
//      same size and element-wise equal pairs, duplicates in insertion order) plus
//      operator<=> (synth-three-way lexicographic on pairs), std::swap, erase_if.
#include <map>
#include <cstdio>
#include <string>
#include <type_traits>

int main() {
  std::multimap<int, char> a{{1, 'a'}, {1, 'b'}, {2, 'c'}};
  std::multimap<int, char> b{{1, 'a'}, {1, 'b'}, {2, 'c'}};
  std::multimap<int, char> c{{1, 'a'}, {1, 'b'}, {2, 'd'}};
  std::multimap<int, char> d{{1, 'a'}, {1, 'b'}};
  std::printf("eq=%d ne=%d lt=%d gt=%d le=%d ge=%d\n",
              a == b, a != c, a < c, c > a, a <= b, a >= c);
  auto r = (a <=> c);
  std::printf("sp_lt=%d sp_eq=%d\n", (int)(r < 0), (int)((a <=> b) == 0));
  // prefix compare: fewer elements is smaller
  std::printf("prefix_sp_lt=%d\n", (int)((d <=> a) < 0));
  // equivalence order matters: same keys, different duplicate insertion order
  std::multimap<int, char> o1{{1, 'a'}, {1, 'b'}}, o2{{1, 'b'}, {1, 'a'}};
  std::printf("order_eq=%d order_sp=%d\n", o1 == o2, (int)((o1 <=> o2) < 0));
  // std::swap(multimap) specializes the algorithm (constant time, noexcept)
  constexpr bool nsw = noexcept(std::swap(a, b));
  std::swap(a, d);
  std::printf("swap_noexcept=%d a_size=%zu d_size=%zu\n", (int)nsw, a.size(), d.size());
  // erase_if is also listed in the Non-member table
  auto n = std::erase_if(a, [](const auto& p){ return p.first == 1; });
  std::printf("erase_if=%zu size=%zu\n", (size_t)n, a.size());
  // std::string keys
  std::multimap<std::string, int> s1{{"x", 1}}, s2{{"y", 1}};
  std::printf("str_lt=%d str_eq=%d\n", s1 < s2, s1 == s1);
  return 0;
}
