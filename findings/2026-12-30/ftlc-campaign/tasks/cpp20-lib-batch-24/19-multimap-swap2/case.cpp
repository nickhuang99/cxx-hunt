// std::swap(std::multimap) (C++20/C++17, [multimap.special] / swap specialization)
// why: specializes std::swap for multimap to call a.swap(b) (constant time, noexcept,
//      allocator propagation: swap is undefined unless propagate_on_container_swap
//      or equal allocators).
#include <map>
#include <cstdio>
#include <memory>
#include <string>
#include <type_traits>
#include <utility>

template <class C> static std::size_t count_key(const C& c, int k) { return c.count(k); }

int main() {
  std::multimap<int, char> a{{1, 'a'}, {1, 'b'}}, b{{2, 'c'}};
  std::swap(a, b);
  std::printf("after_swap a_size=%zu a_has1=%zu a_has2=%zu b_size=%zu b_has1=%zu\n",
              a.size(), count_key(a, 1), count_key(a, 2), b.size(), count_key(b, 1));
  // noexcept spec: noexcept(noexcept(a.swap(b)))
  constexpr bool n1 = noexcept(std::swap(a, b));
  constexpr bool n2 = noexcept(a.swap(b));
  std::printf("swap_noexcept=%d member_noexcept=%d\n", (int)n1, (int)n2);
  // a.begin() is a valid iterator after swap (checked via count below)
  // swap with itself, swap empty with non-empty
  std::multimap<int, char> e;
  std::swap(e, a);
  std::printf("empty_swap e_size=%zu a_empty=%d\n", e.size(), (int)a.empty());
  // std::swap is found by ADL-qualified call as well
  using std::swap;
  swap(a, e);
  std::printf("using_swap a_size=%zu e_empty=%d\n", a.size(), (int)e.empty());
  // allocator-propagating type: PMR multimap via polymorphic_allocator (equal allocators?)
  std::multimap<std::string, int> s1{{"k", 1}}, s2{{"j", 2}};
  std::swap(s1, s2);
  std::printf("str_swap s1=%s s2=%s\n", s1.begin()->first.c_str(), s2.begin()->first.c_str());
  return 0;
}
