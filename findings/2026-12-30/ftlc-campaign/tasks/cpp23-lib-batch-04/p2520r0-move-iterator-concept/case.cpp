#include <iterator>
#include <vector>
#include <ranges>
#include <cstdio>
// P2520R0: std::move_iterator::iterator_concept (not always input_iterator)
struct InIt { using iterator_concept = std::input_iterator_tag; using value_type = int; using difference_type = int;
  int* p{}; int operator*() const { return *p; } InIt& operator++(){++p;return *this;} void operator++(int){++p;} bool operator==(const InIt& o) const {return p==o.p;} };
int main(){ std::vector<int> v{1,2,3};
  using RA = std::move_iterator<std::vector<int>::iterator>;
  static_assert(std::is_same_v<RA::iterator_concept, std::random_access_iterator_tag>);
  static_assert(std::is_same_v<std::move_iterator<InIt>::iterator_concept, std::input_iterator_tag>);
  static_assert(std::random_access_iterator<RA>);
  std::move_iterator it(v.begin()); std::printf("%d\n", *it); }
