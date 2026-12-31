#include <cstdio>
struct S { int val = 1; };
int main(){
  int x = 1;
  int y = undef_name;
  S s; int z = s.vale;
  std::printf("%d\n", x + y + z);
  return 0;
}
