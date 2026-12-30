#include <new>
#include <iostream>
#include <type_traits>
int main(){
  // std::nothrow_t / std::nothrow (C++20 change is LWG 2510-era explicit ctor + constexpr-ness of the tag)
  std::nothrow_t nt;
  (void)nt;
  std::cout << std::boolalpha;
  std::cout << "default=" << std::is_default_constructible_v<std::nothrow_t> << "|";
  std::cout << "nothrow_dc=" << std::is_nothrow_default_constructible_v<std::nothrow_t> << "|";
  std::cout << "empty=" << std::is_empty_v<std::nothrow_t> << "|";
  const std::nothrow_t& ref = std::nothrow;
  (void)ref;
  int* p = new (std::nothrow) int(7);
  std::cout << "alloc=" << (p != nullptr ? *p : -1) << "|";
  delete p;
  // boundary: huge allocation must return nullptr, not throw
  int* big = new (std::nothrow) int[100000000000ull];
  std::cout << "big_null=" << (big == nullptr) << "|";
  delete[] big;
  void* q = ::operator new(16, std::nothrow);
  std::cout << "raw=" << (q != nullptr) << "|";
  ::operator delete(q);
  // boundary: explicit constructor blocks copy-initialization
  std::cout << "\n";
}
