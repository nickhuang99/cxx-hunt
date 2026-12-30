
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

// input_or_output_iterator: weakly_incrementable + *i referenceable; bare struct fails
struct Bare { using difference_type = std::ptrdiff_t; };
struct OnlyDeref {
  using difference_type = std::ptrdiff_t;
  int& operator*() const;
};
struct IncNoDeref {
  using difference_type = std::ptrdiff_t;
  IncNoDeref& operator++(); IncNoDeref operator++(int);
  IncNoDeref& operator*() const;
};
struct It {
  using difference_type = std::ptrdiff_t;
  int* p = nullptr;
  int& operator*() const { return *p; }
  It& operator++() { ++p; return *this; }
  It operator++(int) { auto t = *this; ++p; return t; }
};
int main(){
  std::printf("ptr=%d bare=%d onlyderef=%d incnoderef=%d it=%d viter=%d backins=%d\n",
    (int)std::input_or_output_iterator<int*>, (int)std::input_or_output_iterator<Bare>,
    (int)std::input_or_output_iterator<OnlyDeref>, (int)std::input_or_output_iterator<IncNoDeref>,
    (int)std::input_or_output_iterator<It>,
    (int)std::input_or_output_iterator<std::vector<int>::iterator>,
    (int)std::input_or_output_iterator<std::back_insert_iterator<std::vector<int>>>);
  static_assert(std::input_or_output_iterator<int*>);
  static_assert(!std::input_or_output_iterator<OnlyDeref>);
  return 0;
}
