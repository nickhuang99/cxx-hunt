#include <type_traits>
#include <functional>
#include <cstdio>
int main(){
  printf("%d %d\n",
         (int)std::is_same_v<std::common_reference_t<int&, std::reference_wrapper<int>&>, int&>,
         (int)std::is_same_v<std::common_reference_t<const int&, std::reference_wrapper<int>&>, int>);
}
