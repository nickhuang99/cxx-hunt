#include <vector>
#include <cstdio>
int main(){
  std::vector<bool> v{false, true, false};
  std::vector<bool>::reference r = v[0];
  r = true;
  v[1].flip();
  bool flip0 = r;
  r.flip();
  printf("%zu %d %d %d %d\n", v.size(), (int)v[0], (int)v[1], (int)v[2], (int)flip0);
}
