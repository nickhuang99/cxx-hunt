// C++17 probe: std::static_pointer_cast<B>(std::move(d)) in C++17 must bind the
// const shared_ptr<U>& overload ([util.smartptr.shared.cast] p1..p8: the rvalue
// overloads are (since C++20)).  It must NOT move from d.
#include <memory>
#include <cstdio>
struct B { virtual ~B(){} };
struct D : B {};
int main(){
  auto d = std::make_shared<D>();
  auto b = std::static_pointer_cast<B>(std::move(d));
  printf("b=%d d_empty=%d\n", (int)(b != nullptr), (int)(d == nullptr));
  return (d == nullptr) ? 1 : 0;
}
