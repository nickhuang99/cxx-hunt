#include <functional>
#include <cstdio>
int main(){
  printf("%d %d\n", (int)std::is_same_v<std::unwrap_reference_t<std::reference_wrapper<int>>, int&>,
    (int)std::is_same_v<std::unwrap_reference_t<int>, int>); }
