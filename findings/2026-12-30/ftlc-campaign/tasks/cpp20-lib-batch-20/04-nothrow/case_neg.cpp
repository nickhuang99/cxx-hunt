#include <new>
#include <type_traits>
int main(){
  // negative: nothrow_t ctor is explicit since C++11 (LWG 2510) -> copy-init must be ill-formed
  std::nothrow_t t = 1;
  (void)t;
}
