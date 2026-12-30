#include <memory>
#include <type_traits>
struct NoPointerTo { int x; };
int main(){
  int v = 1;
  // negative: non-specialized pointer_traits with no static pointer_to -> must be a compile-time error
  auto p = std::pointer_traits<NoPointerTo>::pointer_to(v);
  (void)p;
}
