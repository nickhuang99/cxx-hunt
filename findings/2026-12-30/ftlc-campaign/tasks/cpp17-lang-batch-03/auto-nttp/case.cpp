// P0127R2 Non-type template parameters with auto type (FTM) — C++17
// Reference: cppreference language/template_parameters.html; ISO N4659 [temp.param]
// Why: let the template argument's type be deduced at the use site instead of a verbose placeholder type.
#include <iostream>

template <auto N>
struct Constant {
  static constexpr auto value = N;
};

int g = 5;

template <auto... Ns>
int count_pack() {
  return sizeof...(Ns);
}

int main() {
  int same_ptr = (Constant<&g>::value == &g) ? 1 : 0;
  std::cout << Constant<42>::value << ' ' << Constant<'A'>::value << ' '
            << Constant<true>::value << ' ' << same_ptr << ' '
            << count_pack<1, 'a', true>() << '\n';
  return 0;
}
