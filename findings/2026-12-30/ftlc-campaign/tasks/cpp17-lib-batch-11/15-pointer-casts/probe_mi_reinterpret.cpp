// [util.smartptr.shared.cast] p7,8: reinterpret_pointer_cast evaluates reinterpret_cast<Y*>(r.get()).
// Multiple inheritance: B* is not at C* by 0; known #993 (still reproduces on 0.5.5).
#include <memory>
#include <cstdio>
struct A { int a = 1; };
struct B { int b = 2; };
struct C : A, B {};
int main(){
  auto p = std::make_shared<C>();
  auto q = std::reinterpret_pointer_cast<B>(p);
  printf("same_ptr=%d\n", (int)((void*)q.get() == (void*)reinterpret_cast<B*>(p.get())));
  return 0;
}
