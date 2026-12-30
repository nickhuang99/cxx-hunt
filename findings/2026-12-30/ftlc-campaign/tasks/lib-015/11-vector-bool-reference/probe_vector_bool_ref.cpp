#include <vector>
#include <type_traits>
#include <cstdio>
int main(){
  std::vector<bool> v{false,true};
  using R = std::vector<bool>::reference;
  printf("same_boolref=%d size=%zu\n", (int)std::is_same_v<R,bool&>, sizeof(R));
  R r = v[0];
  r = true;
  printf("v0=%d\n", (int)v[0]);
}
