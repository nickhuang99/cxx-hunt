// minimal repro variant 2: the same inside a non-template function body (not a constant initializer)
#include <iostream>
struct X {};
int main(){
  constexpr bool b = requires { typename X::nope; };
  std::cout << b << "\n";
}
