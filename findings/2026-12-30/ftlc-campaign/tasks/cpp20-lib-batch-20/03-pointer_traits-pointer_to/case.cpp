#include <memory>
#include <iostream>
#include <type_traits>
struct Fancy {
  using element_type = int;
  int* p;
  static Fancy pointer_to(int& r) { return Fancy{&r}; }
  int& operator*() const { return *p; }
};
struct NoPointerTo {};
template <class P> concept has_pointer_to = requires(typename std::pointer_traits<P>::element_type& r) { std::pointer_traits<P>::pointer_to(r); };
int main(){
  // C++20: pointer_traits<T*>::pointer_to became constexpr
  static constexpr int c = 5;
  constexpr const int* cp = std::pointer_traits<const int*>::pointer_to(c);
  static_assert(*cp == 5);
  std::cout << "cxp=" << (*cp == 5) << "|";
  static_assert(std::is_same_v<std::pointer_traits<const int*>::pointer, const int*>);
  static_assert(std::is_same_v<std::pointer_traits<Fancy>::element_type, int>);
  // non-specialized version calls Ptr::pointer_to
  int x = 9;
  Fancy f = std::pointer_traits<Fancy>::pointer_to(x);
  std::cout << "fancy=" << (*f) << "|";
  std::cout << "nopt=" << has_pointer_to<NoPointerTo> << "|";
  std::cout << "haspt=" << has_pointer_to<Fancy> << "|";
  // noexcept-ness on the raw-pointer specialization
  std::cout << "noex=" << noexcept(std::pointer_traits<int*>::pointer_to(x)) << "|";
  std::cout << "\n";
}
