
#include <iterator>
#include <concepts>
#include <type_traits>
#include <cstdio>
#include <cstddef>
#include <vector>
#include <list>
#include <forward_list>
#include <string>
#include <iterator>

// input_iterator: int* and InIter yes; output-only tag no; int** no (int** is forward though) -> use istream_iterator
#include <sstream>
struct InIter {
  using iterator_concept = std::input_iterator_tag;
  using value_type = int;
  using difference_type = std::ptrdiff_t;
  int* p = nullptr;
  int operator*() const { return *p; }
  InIter& operator++() { ++p; return *this; }
  InIter operator++(int) { auto t = *this; ++p; return t; }
  bool operator==(const InIter&) const = default;
};
struct OutOnly {
  using iterator_concept = std::output_iterator_tag;
  using value_type = void;
  using difference_type = std::ptrdiff_t;
  int* p = nullptr;
  int& operator*() const { return *p; }
  OutOnly& operator++() { ++p; return *this; }
  OutOnly operator++(int) { auto t = *this; ++p; return t; }
  bool operator==(const OutOnly&) const = default;
};
int main(){
  std::istringstream ss("1 2");
  std::istream_iterator<int> is(ss), eos;
  std::printf("ptr=%d viter=%d initer=%d outonly=%d istream_it=%d backins=%d\n",
    (int)std::input_iterator<int*>, (int)std::input_iterator<std::vector<int>::iterator>,
    (int)std::input_iterator<InIter>, (int)std::input_iterator<OutOnly>,
    (int)std::input_iterator<std::istream_iterator<int>>,
    (int)std::input_iterator<std::back_insert_iterator<std::vector<int>>>);
  static_assert(std::input_iterator<int*>);
  static_assert(!std::input_iterator<OutOnly>);
  return 0;
}
