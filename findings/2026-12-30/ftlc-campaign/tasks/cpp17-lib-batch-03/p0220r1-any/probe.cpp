// probe: any_cast reference/const-reference, large object, move-only rejection (compile-fail doc)
#include <any>
#include <cstdio>
struct Big { char b[128]; int v; };
int main(){
  std::any a = Big{};
  std::any_cast<Big&>(a).v = 7;
  const std::any& ca = a;
  std::printf("%d %d %zu\n", std::any_cast<Big&>(a).v, std::any_cast<const Big&>(ca).v, sizeof(Big));
  std::any c;
  c = 5;
  std::printf("%d\n", std::any_cast<int>(c));
  return 0;
}
