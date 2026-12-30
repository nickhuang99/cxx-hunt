#include <iterator>
#include <vector>
#include <iostream>
#include <type_traits>
#include <list>
// legacy-style iterator WITHOUT pointer typedef, plus iterator_concept (C++20)
struct LegacyIter {
  using difference_type = long;
  using value_type = int;
  using reference = int&;
  using iterator_category = std::input_iterator_tag;
  int* p;
  int& operator*() const { return *p; }
  LegacyIter& operator++() { ++p; return *this; }
  LegacyIter operator++(int) { auto t = *this; ++p; return t; }
  bool operator==(const LegacyIter& o) const { return p == o.p; }
};
struct WithConcept : LegacyIter { using iterator_concept = std::random_access_iterator_tag; };
// cppreference: user specializations of iterator_traits may define iterator_concept (since C++20)
namespace std {
  template <> struct iterator_traits<WithConcept> {
    using value_type = int; using difference_type = long;
    using pointer = void; using reference = int&;
    using iterator_category = std::input_iterator_tag;
    using iterator_concept = std::random_access_iterator_tag;
  };
}
int main(){
  std::cout << std::boolalpha;
  static_assert(std::is_same_v<std::iterator_traits<int*>::value_type, int>);
  static_assert(std::is_same_v<std::iterator_traits<int*>::difference_type, std::ptrdiff_t>);
  static_assert(std::is_same_v<std::iterator_traits<int*>::iterator_category, std::random_access_iterator_tag>);
  static_assert(std::is_same_v<std::iterator_traits<const int*>::value_type, int>);
  std::cout << "ptr=1|";
  // C++20: pointer defaults to void when the iterator has no pointer typedef
  static_assert(std::is_same_v<std::iterator_traits<LegacyIter>::pointer, void>);
  static_assert(std::is_same_v<std::iterator_traits<LegacyIter>::value_type, int>);
  static_assert(std::is_same_v<std::iterator_traits<LegacyIter>::iterator_category, std::input_iterator_tag>);
  std::cout << "legacy=1|";
  // user specialization with iterator_concept (cppreference: may define the nested type iterator_concept)
  static_assert(std::is_same_v<std::iterator_traits<WithConcept>::iterator_concept, std::random_access_iterator_tag>);
  std::cout << "concept=1|";
  // container iterators: iterator_category is the legacy tag (forward/random access), no iterator_concept required on the traits
  static_assert(std::is_same_v<std::iterator_traits<std::vector<int>::iterator>::iterator_category, std::random_access_iterator_tag>);
  static_assert(std::is_same_v<std::iterator_traits<std::list<int>::iterator>::iterator_category, std::bidirectional_iterator_tag>);
  std::cout << "cat=1|";
  // boundary: SFINAE-friendliness on a non-iterator type
  struct NotIter {};
  std::cout << "sfinae=" << !std::is_default_constructible_v<std::iterator_traits<NotIter>> << "|";
  std::cout << "\n";
}
